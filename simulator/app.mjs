import { PreviewDisplay, SvgDisplay } from '/sdk/browser/display.mjs';
import { createControls, shownControls } from '/sdk/browser/controls.mjs';
import { renderScreen } from '/harness/screen.mjs';

const $ = id => document.getElementById(id);
const names = ['C','C♯','D','D♯','E','F','F♯','G','G♯','A','A♯','B'];
const keymap = ['a','w','s','e','d','f','t','g','y','h','u','j','k','o','l','p',';',"'",'[',']','z','x','c','v'];
const noteName = note => names[note % 12] + (Math.floor(note / 12) - 1);
const response = async url => { const result = await fetch(url); if (!result.ok) throw new Error(`Could not load ${url}`); return result; };
const [manifest, artwork, bytes] = await Promise.all([
  response('/preview/manifest.json').then(r => r.json()), response('/preview/panel.svg').then(r => r.text()),
  response('/sim/sim.wasm').then(r => r.arrayBuffer()),
]);
const display = new PreviewDisplay(await WebAssembly.compile(bytes));
const scene = new SvgDisplay(artwork, manifest.graphics);
const controls = createControls(manifest.definition);
const api = display.api;
const values = controls.defaults();
const noteSources = new Map();
const machineValues = [0, 0, 0, 32767, Math.round(controls.defaults().track * 32767), 0, 0, Math.round(controls.defaults().octave * 32767)];
let pendingPage = 0, secondPage = false, midiAccess = null, last = performance.now(), elapsed = 0;
api.sim_reset();

function updateLabels() {
  const octave = Math.floor(machineValues[7] * 4 / 32768) - 2;
  const offset = octave * 12;
  $('tempo-value').textContent = machineValues[0] === 0 ? 'WAIT' : `${Math.floor(machineValues[0] * 180 / 32767)} BPM`;
  $('accidentals-value').textContent = ['OFF', '1', '2', '3', 'SIGNATURE'][Math.floor(machineValues[1] * 5 / 32768)];
  $('low-value').textContent = noteName(53 + offset + Math.floor(machineValues[2] * 23 / 32767));
  $('high-value').textContent = noteName(53 + offset + Math.floor(machineValues[3] * 23 / 32767));
  const target = Math.floor(machineValues[4] * 9 / 32768);
  $('track-value').textContent = target ? String(target) : 'OFF';
  $('difficulty-value').textContent = String(1 + Math.floor(machineValues[5] * 5 / 32768));
  $('lengths-value').textContent = ['OFF','1','2','3'][Math.floor(machineValues[6] * 4 / 32768)];
  $('octave-value').textContent = octave > 0 ? `+${octave}` : String(octave);
  $('written-range').textContent = `${noteName(53 + offset)}–${noteName(76 + offset)} · two octaves`;
  for (const key of document.querySelectorAll('[data-note]')) {
    const name = noteName(Number(key.dataset.note) + offset);
    key.setAttribute('aria-label', name);
    if (!key.classList.contains('black')) key.textContent = name;
  }
}
function render(elapsedQ10 = 0) {
  const shown = secondPage ? [4, 5, 6, 7] : [0, 1, 2, 3];
  const input = shownControls(controls.q31(values), shown);
  scene.apply(display.tick(input, elapsedQ10, 0, 11));
  $('screen').innerHTML = renderScreen(values, 'routing', null, scene.svg(), controls, shown, scene.header);
  $('status').textContent = Math.floor(machineValues[0] * 180 / 32767) === 0 ? 'WAIT' : api.sim_playing() ? 'PLAYING' : 'PLAY A NOTE';
  $('score').textContent = api.sim_score();
  $('attempts').textContent = api.sim_attempts();
  for (const button of document.querySelectorAll('[data-page]')) {
    const number = Number(button.dataset.page);
    const active = number === 1;
    button.classList.toggle('active', active);
    if (number === 1) button.setAttribute('aria-pressed', String(active));
    else button.removeAttribute('aria-pressed');
  }
}
function tick() { const us = Math.min(Math.round(elapsed), 1000000); api.sim_tick(us); elapsed = 0; pendingPage = 0; render(Math.round(us * 1024 / 1000000)); }
function step(now) {
  elapsed += Math.min(Math.max(now - last, 0), 1000) * 1000;
  last = now;
  if (elapsed >= 16667) tick();
  requestAnimationFrame(step);
}
function setParameter(slot, word) {
  machineValues[slot] = Math.max(0, Math.min(32767, word));
  values[controls.parameters[slot].id] = machineValues[slot] / 32767;
  api.sim_parameter(slot, machineValues[slot]);
  updateLabels();
}
$('tempo').addEventListener('input', e => { secondPage = false; setParameter(0, Math.round(Number(e.target.value) * 32767 / 180)); });
$('accidentals').addEventListener('input', e => { secondPage = false; setParameter(1, Math.floor((Number(e.target.value) + 0.5) * 32768 / 5)); });
$('track').addEventListener('input', e => { secondPage = true; setParameter(4, Math.floor((Number(e.target.value) + 0.5) * 32768 / 9)); });
$('difficulty').addEventListener('input', e => { secondPage = true; setParameter(5, Math.floor((Number(e.target.value) - 0.5) * 32768 / 5)); });
$('lengths').addEventListener('input', e => { secondPage = true; setParameter(6, Math.floor((Number(e.target.value) + 0.5) * 32768 / 4)); });
$('octave').addEventListener('input', e => { secondPage = true; setParameter(7, Math.floor((Number(e.target.value) + 2.5) * 32768 / 4)); });
$('encoder-page').addEventListener('click', () => { secondPage = !secondPage; render(); });
for (const [id, slot] of [['low', 2], ['high', 3]]) $(id).addEventListener('input', e => {
  let choice = Number(e.target.value);
  const other = slot === 2 ? $('high') : $('low');
  if ((slot === 2 && choice > Number(other.value)) || (slot === 3 && choice < Number(other.value))) {
    other.value = choice;
    setParameter(slot === 2 ? 3 : 2, Math.ceil(choice * 32767 / 23));
  }
  setParameter(slot, Math.ceil(choice * 32767 / 23));
});
for (const button of document.querySelectorAll('[data-page]')) button.addEventListener('click', () => {
  const pressed = Number(button.dataset.page);
  // Stock delivers the last page key seen in a GUI tick. M1 also selects the
  // machine page; all four keys reach the actual machine control callback.
  pendingPage = pressed; api.sim_page(pendingPage);
  tick();
});
function keyVisual(note) {
  document.querySelector(`[data-note="${note}"]`)?.classList.toggle('active', (noteSources.get(note)?.size || 0) > 0);
}
function noteOn(note, velocity, source) {
  if (note < 53 || note > 76) return;
  const sources = noteSources.get(note) || new Set();
  if (sources.has(source)) return;
  sources.add(source); noteSources.set(note, sources); keyVisual(note);
  api.sim_note(note, velocity, 1);
}
function noteOff(note, source) {
  const sources = noteSources.get(note);
  if (!sources?.delete(source)) return;
  if (!sources.size) { noteSources.delete(note); api.sim_note(note, 0, 0); }
  keyVisual(note);
}
let white = 0;
for (let note = 53; note <= 76; ++note) {
  const black = [1,3,6,8,10].includes(note % 12), key = document.createElement('button');
  key.type = 'button'; key.className = `key${black ? ' black' : ''}`; key.dataset.note = note;
  key.setAttribute('aria-label', noteName(note));
  if (black) key.style.left = `calc(${white / 14 * 100}% - 2.1%)`;
  else { key.textContent = noteName(note); ++white; }
  key.addEventListener('pointerdown', e => { e.preventDefault(); key.setPointerCapture(e.pointerId); noteOn(note, 100, 'pointer'); });
  key.addEventListener('pointerup', () => noteOff(note, 'pointer'));
  key.addEventListener('pointercancel', () => noteOff(note, 'pointer'));
  $('keyboard').append(key);
}
window.addEventListener('keydown', e => {
  if (e.repeat || e.target instanceof HTMLInputElement || e.ctrlKey || e.metaKey || e.altKey) return;
  const index = keymap.indexOf(e.key.toLowerCase());
  if (index >= 0) { e.preventDefault(); noteOn(53 + index, 100, 'computer'); }
});
window.addEventListener('keyup', e => {
  const index = keymap.indexOf(e.key.toLowerCase());
  if (index >= 0) noteOff(53 + index, 'computer');
});
window.addEventListener('blur', () => {
  for (const [note, sources] of noteSources) if (sources.has('computer')) noteOff(note, 'computer');
});
function updateMidi() {
  const inputs = [...midiAccess.inputs.values()].filter(input => input.state === 'connected');
  $('midi-status').textContent = inputs.length ? inputs.map(input => input.name).join(', ') : 'MIDI enabled; no keyboard found.';
  for (const input of inputs) input.onmidimessage = event => {
    const [status, pitch, velocity = 0] = event.data;
    const type = status & 0xf0, source = `midi-${input.id}-${status & 15}`;
    if (type === 0x90 && velocity) noteOn(pitch, velocity, source);
    else if (type === 0x80 || (type === 0x90 && !velocity)) noteOff(pitch, source);
  };
}
$('midi').addEventListener('click', async () => {
  if (!navigator.requestMIDIAccess) { $('midi-status').textContent = 'Web MIDI unavailable here. Open this address in Chrome or Edge.'; return; }
  try { midiAccess = await navigator.requestMIDIAccess(); midiAccess.onstatechange = updateMidi; updateMidi(); $('midi').textContent = 'MIDI enabled'; }
  catch { $('midi-status').textContent = 'MIDI permission was denied or is unavailable.'; }
});
updateLabels(); tick(); requestAnimationFrame(step);
