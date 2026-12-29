# Todo

- [ ] Accelerometer must be not shown in settings if there is no accelerometer available
- [ ] Sound - to check
- [ ] transparency
- [ ] Fullscreen is not working correctly
- [ ] Web version: Sound is a little bit delayed
- [ ] Cheats quick and quicklollypop are in a conflict. Possible solution: rename cheat quick to fast.
- [ ] Audio Issue: High-pitched sound effects reported - investigate if audio is being played at incorrect speed/pitch
- [ ] Audio Issue: Some audio files appear to be missing or not loading properly
- [ ] User Report: Audio in gameplay video sounds distorted (possibly sped up) - verify audio playback rate is correct
- [ ] Undefined behavior in `Decor.cpp:5615`: when there is no door near Blupi, `IsDoor()` returns -1 and `1 << (num - 334)` shifts by a negative count (-335). Reported by UBSan. No visible effect is known, because the result is not used when `num` is -1.

## Done

- [x] Player {number} - number should be a letter
- 