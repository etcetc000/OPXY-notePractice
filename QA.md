# Testing Note Practice on an OP-XY

Checks to run on a device with a firmware that includes Note Practice, from top to bottom, in one project:
each section leaves the project ready for the next. To run only some sections, set up what their first
line says. Host tests (`python ../open-xy/sdk.py test --machine .`) don't replace these: they can't hear
the sound or see the screen.

Report a failure with the section, the line and what you saw. A photo of the screen helps.

**This checklist is an example to rewrite for your machine**: it starts with the checks
every synth needs. Adapt them as the machine grows: name its controls where a line says "each control",
remove lines that can't apply, and add the machine's own sections before
[Saving and loading](#saving-and-loading). Note the SDK commit and firmware each full pass used.

AI agents working on the machine's code keep this file up to date as they go: each change that adds,
removes or alters something a person would check on the device updates its lines here.

## Setup

- Build a firmware with the machine ([building firmware](https://github.com/etcetc000/open-xy/blob/staging/docs/build.md#3-add-your-machine))
  and install it.
- Create a new project, **plain**, without Note Practice: give track 1 a stock sound of its own and save it.
  Later steps load it as a project that never had the machine.
- Create another new project, **qa**, for the pass: don't use a project you care about.
- Track 1: Note Practice (Shift + M1 on track 1, then choose it), with one note on step 1 lasting a whole
  bar, so it sounds all the time while the sequencer plays.
- Press play, and leave it playing unless a step says otherwise.

## Firmware basics

- [ ] The OP-XY boots, and stock engines, effects, the sequencer and project save/load work
- [ ] Note Practice is in the engine list of tracks 1-8 (Shift + M1 there), under its name, and in no other
      track's list

## Its page and controls

- [ ] Each control through its whole range, both directions: the sound follows, with no clicks, jumps or
      silence at the ends; the value shown reads in its unit (Hz, ms, %, a name)
- [ ] Choice controls move one choice per detent, both directions, and wrap or stop as the page says
- [ ] Fast turns: the value keeps up, no flicker or slowdown
- [ ] Controls with an alternate (an encoder press, a second page): pressing switches, the page shows
      which is active, and each keeps its own value
- [ ] The page while playing and while stopped, and after leaving it and coming back: nothing stale,
      missing or drawn twice
- [ ] Every key across the keyboard's octaves starts a note at its pitch, and releasing it ends the note;
      no note gets stuck, also after long holds
- [ ] Chords and fast repeated notes: every note sounds and ends
- [ ] M2 and M3 (envelope and filter) change the sound as on a stock engine

## Parameter locks

- [ ] Lock each control on a step (hold the step, turn the knob): it plays on that step, and the page
      shows the lock while the step is held
- [ ] Several locks on one step, and locks on neighbouring steps: each plays as written
- [ ] Clear the locks: the control plays its own value again

## LFOs

- [ ] The track's LFO (M4) lists the machine's controls by their names, and moving one of them is heard,
      stopped and playing
- [ ] The LFO on a choice control switches choices as it moves, and nothing freezes
- [ ] Rate, depth and shape behave as on a stock engine; turning the LFO off stops the movement

Then turn the LFO off.

## Patterns, scenes and songs

- [ ] Give the track a second pattern with different values: each pattern keeps its own
- [ ] Copy a pattern: the copy holds the same values, and changing one leaves the other alone
- [ ] Switch between the patterns while playing and while stopped: the sound and the page follow at once
- [ ] Make scenes 1 and 2 with the two patterns, and a song of scene 1 then scene 2, looping: each scene
      plays its own values from its first bar, on every pass

Then play scene 1.

## Presets

- [ ] Shift + track key lists presets: Note Practice's are listed where they belong, and choosing one sets its
      values
- [ ] Save the track's sound as a preset, change it, load the preset: the saved values come back
- [ ] A stock preset loaded on a track holding Note Practice (and the reverse) gives what it says, with no stray
      values

## Mute

- [ ] Mute the track (hold aux and press the track's key): it's silent, with no click or tail left behind;
      unmute: it plays as before
- [ ] The same from the mixer
- [ ] Muted in scene 2 only: switching between scenes 1 and 2 mutes and unmutes it

Unmute it everywhere.

## Saving and loading

- [ ] Save **qa**, power off and on, load it: the machine is there with every value as you left it, on
      each pattern
- [ ] Change a value, wait a few seconds and power off without saving: the OP-XY starts normally, and
      **qa** loads as last saved
- [ ] Load **plain**: track 1 has its own sound, nothing of **qa** shows. Load **qa** again: all back
- [ ] While playing, load **plain** and then **qa** again: nothing freezes, no stray values
- [ ] Create a new project: put Note Practice on a track; it starts at its defaults
- [ ] On a firmware without Note Practice, open **qa**: it loads, and the rest of the project plays

## CPU

- [ ] Follow [hardware profiling](https://github.com/etcetc000/open-xy/blob/staging/docs/profiling.md):
      a profiling build from the committed source, a run collected at the machine's heaviest setting, and
      the readout kept with the commit it measured

## In the builder

Once the machine's catalog entry is merged and released (the beta site from `staging`, open-xy.com from
`main`; see [submitting a machine](https://github.com/etcetc000/open-xy/blob/staging/docs/catalog.md#submit-a-machine)):

- [ ] The machine list shows Note Practice as Community, with its name, maintainer and description
- [ ] Filtering by its kind (synths) lists it, and filtering by the other kinds doesn't
- [ ] Searching its name, and each of its keywords, finds it; its details panel lists its keywords, and
      clicking one lists it among that keyword's machines
- [ ] Choosing it builds a firmware that includes it, and that firmware passes
      [Firmware basics](#firmware-basics)

## Known limits

Not failures, but worth confirming they haven't changed. List what the machine can't do yet, and stock
behaviour that looks like a bug but isn't.
# Prototype-specific checks (pending implementation)

Check the second encoder's OFF, 1, 2, 3 and SIGN settings. OFF generates
only natural notes; levels 1–3 introduce progressively more accidentals, at roughly
30%, 55% and 75% over a wide range. Level 1 uses sharps; levels 2–3 show
sharps and flats. Accidentals apply only to their own notes; a following
natural note needs no natural sign. SIGNATURE
shows sharps or flats after the clef, generates notes from the indicated major
key, and changes the key at each new bar. Try both a full and a one-note range;
OFF should show NO NOTES IN RANGE if that range contains only an accidental.
In SIGN mode, the major and relative minor names appear above the clef and
match the displayed key signature. Check both treble and bass clefs.
Press an encoder to switch pages; the second page's first encoder selects
TRACK OFF or 1–8, defaulting to 3. The screen reports NO ROUTE
in older builds. In this experimental build, check OFF is silent and each track
1–8 sounds its own instrument, including releases, repeats and chords.
The second encoder on that page selects difficulty 1–5. Check nearby notes at
1, mostly small intervals with occasional four-semitone jumps at 2, more
four-semitone and rare five-semitone jumps at 3, repeated
melodic patterns at 2–4 and wider jumps at 5. Try narrow ranges,
accidentals and key signatures at every level; notes must stay in range.
Check that a pitch doesn't appear more than three times in succession, including
across bars, when another pitch within the difficulty's jump limit is available.
If none is available, repeating is expected.
At zero and nonzero tempo, unanswered notes are neutral, including the current
note. Play both correct and incorrect notes: in WAIT, a correct note turns white; an
incorrect note advances immediately and replaces the target with a red note at
the played pitch. Both stay visible until the bar changes. Check black-key
mistakes and multiple mistakes in the same bar.
Check the fourth encoder on the second page: octave 0 uses treble clef; +1
raises the written range an octave; -1 and -2 use bass clef and lower it by
one and two octaves. Play the same physical keys at each setting, including
wrong notes, and check accidentals and ledger lines at the range extremes.

On the device, check WAIT and timed play, low/high pitch
range, score, correct and incorrect pitches, staff lines and natural signs.
In WAIT, notes advance with no M1 press. Set a nonzero tempo: the score stays
still until a note is pressed, then moves left at that tempo. Return to WAIT,
then turn the tempo up again: the score stays still until the next note press.
In timed mode the play line begins on the first note near the clef, and a new
note enters as each old note leaves; there is no eight-note redraw. In
SIGNATURE mode, check that each key change matches every note on the staff.
The third encoder on page two selects Lengths OFF or 1–3. OFF shows quarter
notes; 1 favors half notes, with rare whole notes; 2–3 introduce eighth notes.
Check whole, half, quarter and eighth symbols including red and white feedback.
The eighth-note flag is filled and follows the note's white, blue or red color.
In WAIT, a key press advances regardless of length. At 60 BPM, quarter, half,
whole and eighth notes last 1, 2, 4 and 0.5 seconds before the next note.
In timed mode the gray line marks the onset. Play upcoming notes early and
current notes late: correct early and late notes turn blue, wrong notes red,
and EARLY, LATE, GOOD or PERFECT appears above the staff, aligned with each
played note. Check multiple
early notes retain their labels as the score moves. Switching between
WAIT and a numbered tempo regenerates the notes and resets the position.
Let a note leave the left edge without playing it, then play the next visible
note: the vanished note counts once as missed and cannot consume that input.
Timed practice currently continues after leaving the page; set tempo to WAIT
before leaving. Verify that CV and gate are silent while the machine owns the
CV track. Check held notes end when changing route, leaving the track or loading
a project. Do not treat a host test as a
hardware pass.

With external CV equipment disconnected, save a disposable project containing
Note Practice and back up its `.xy` and `.oxy` files. On stock firmware, open
the project and verify that its other tracks and patterns still work. CV may use
the machine's saved control values. This requires a separately authorized
firmware installation and has not yet been tested on a device.
