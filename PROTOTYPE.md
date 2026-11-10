# Prototype status

The game has been tested in the separate simulator, not on an OP-XY. Its
`inputNotes` dependency is currently an unpublished SDK change. The standard
SDK preview does not run the track-control callback; use the simulator to play
the game with MIDI or the simulated keyboard.

The selected output track is a placeholder: the SDK cannot yet forward live
note presses and releases to another instrument. Octave settings transpose the
written score and map the same input keys to it; they do not change the
device's keyboard octave or transpose instrument audio. The screen says
`NO ROUTE` until note forwarding exists. The SDK does not report whether the
machine's page is visible to its control callback, so timed practice continues
when leaving the screen; press M1 to stop it first. Device timing, input pitch
semantics and rendering require hardware verification.

On stock firmware, the project companion is ignored and CV uses the values
saved by Note Practice; disconnect external CV equipment until those values
are checked. Project loading on stock still needs a device test.
