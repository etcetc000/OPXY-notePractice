# Prototype status

The game has been tested in the separate simulator, not on an OP-XY. Its
`inputNotes` dependency is currently an unpublished SDK change. The standard
SDK preview does not run the track-control callback; use the simulator to play
the game with MIDI or the simulated keyboard.

The selected output track forwards live note presses and releases using the
experimental SDK in this routing experiment. OFF disables forwarding. This
routing has host tests but has not been tested on an OP-XY. Octave settings transpose the
written score and map the same input keys to it; they do not change the
device's keyboard octave or transpose instrument audio. The SDK does not report whether the
machine's page is visible to its control callback, so timed practice continues
when leaving the screen; turn tempo to WAIT to stop it first. Device timing, input pitch
semantics and rendering require hardware verification.

On stock firmware, the project companion is ignored and CV uses the values
saved by Note Practice; disconnect external CV equipment until those values
are checked. Project loading on stock still needs a device test.
