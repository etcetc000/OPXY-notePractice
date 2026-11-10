# Prototype status

The game has been tested in the separate simulator, not on an OP-XY. Its
`inputNotes` dependency is currently an unpublished SDK change. The standard
SDK preview does not run the track-control callback; use the simulator to play
the game with MIDI or the simulated keyboard.

The selected output track is a placeholder: the SDK cannot yet forward live
note presses and releases to another instrument. Octave settings transpose the
written score and map the same input keys to it; they do not change the
device's keyboard octave or transpose instrument audio. The screen says
`NO ROUTE` until note forwarding exists. Device visibility, timing, input pitch
semantics and rendering require hardware verification.
