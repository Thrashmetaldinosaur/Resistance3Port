# Changelog

Short, plain-language list of what changed in each release. The full technical notes (with every switch name and
measurement) are in [RELEASE_HISTORY.md](RELEASE_HISTORY.md).

## Next release

- **Remove colour tint** *(`R3_UNTINT`, off by default)*: a new setting that takes the game's colour filter off the picture, for example the yellow-brown one in Haven. In the F10 / F9 menus, the game's Options (PC EFFECTS) and the launcher; works at once, in steps of 10 %.
- **Dark scene brightness** *(`R3_BRIGHTEN`, off by default)*: a new setting for dark places, in the F10 / F9 menus, the game's Options (PC DISPLAY) and the launcher. It brightens the dark and middle tones at once, while black stays black and the colours stay.
- **Less processor time for object motion vectors in crowds** *(`RSX_DLSS_OBJMV_PAL_SIG`, default on; `0` = old)*: to follow a character between frames, its bones were compared with up to 32 other copies of the same model. Copies that are clearly different are now ruled out by a small summary of their bones. Same pairs, so the same picture. Haven (lv3 checkpoint 6): 42.4 -> 44.1 fps with the profiler on.
- **Object motion vectors cost less in busy scenes** *(`RSX_DLSS_OBJMV_PAIR_FAST`, default on; `0` = old)*: the search for each plant's or character's previous copy now walks compact tables instead of the full draw records, and stops early once two identical copies are found. Same pairs, so the same picture (890,000 searches compared, 0 differences). Haven, the dropship at the barn, 1080p DLSS + Frame Generation: 54.1 -> 56.1 fps.
- **Higher frame rate in busy scenes, mostly with Frame Generation** *(`R3_SEMWAIT_PASS`, default on; `0` = old)*: once per frame the renderer waited until the graphics card had finished every visibility check, although the value the game had asked it to wait for arrived a moment later. It now goes on as soon as that value is there. Haven (lv3 checkpoint 6), 1080p DLSS + Frame Generation: 41 -> 60 fps (the frame limit) before Frame Generation.
- **The performance overlay (F3) no longer slows the game down**: while it was shown, the renderer ran its full set of internal timers (about 40 clock reads per draw), the same cost *Run benchmark* had. Resistance 3 at 1080p DLSS, a busy save, overlay on: 49 -> 72 fps, the same as with the overlay off. It now counts frames and draws and times one draw in 61. `R2_RSX_PROF=1` still turns every timer on.
- **Freezes of about 0.4 s with Frame Generation fixed** *(`RSX_PRESENT_SNAP`, default on; `0` = old)*: in some views (Haven, the dropship at the barn, every few seconds) the game draws a single frame into a picture a pixel smaller on each side. That one frame was shown 2 lines shorter than the others, and DLSS Frame Generation set itself up again for the new size and once more for the old one, about 0.2 s each time. The frame is now shown at the same size as the others. The same 40 seconds of that fight, full screen 1080p: 2 double freezes (228 + 191 ms, 217 + 191 ms) before, none after.
- **Regular dips to 40 fps with Frame Generation fixed** *(`R3_DLSS_FG_REFLEX_KEEP`, default on; `0` = old)*: in scenes where the game waits for the graphics thread, the Reflex sleep call was skipped to save time. DLSS Frame Generation needs that call: about 40 frames later it fell back to about 40 fps for a few frames, once or twice a second. The call now runs every frame while frames are generated. Haven, the dropship at the barn, 1080p DLSS + Frame Generation, RTX 5070 Ti: 53.4 -> 57.5 fps, slowest frame 50 -> 28 ms.
- **Bushes and grass no longer blink while the view moves (DLSS and Frame Generation)** *(`RSX_DLSS_OBJMV_OWN_PAIR`, default on; `0` = old)*: while the camera moved, a plant was often matched with another plant of the same kind in the frame before, so DLSS was told it had jumped there, and it showed up in the wrong place for one picture. Each plant is now matched by its own position. Haven ridge, the same walk: from about 10 wrong matches per frame to 0.
- **Soft shadows no longer flicker in rooms with many small objects (DLSS / FSR / XeSS)** *(`RSX_AA_MAT_EQUAL`, default on; `0` = old)*: in the Haven farmhouse the upscaler and the port's ambient occlusion ran on only 1 of 4 frames, because the pass with the materials was taken for decals. Shadows and sharpness pulsed 15 times a second.
- **No more dark flashes around rocks near fires and explosions (DLSS / FSR / XeSS)** *(`RSX_AA_MAT_SMALL`, default on; `0` = old)*: while something burned, the upscaler and the port's ambient occlusion could run twice in one frame, which made the contact shadows twice as dark for that frame, 2 to 5 times a second.
- **The glow of the sun no longer blinks off for single frames (DLSS / FSR / XeSS)** *(`R3_OCC_FLARE_OVER`, default on; `0` = old)*: on Haven ridge, with the sun at the horizon, the upscaler's sub-pixel camera shift could make the game count a pixel or two more visible than possible, and it then drew no glow at all.
- **The performance overlay (F3) shows the frame rate with Frame Generation**: a new line *Shown* counts the frames that reach the screen, generated ones included, next to the game's own frame rate (e.g. Game 60, Shown 120).
- **FPS monitor in the PC menu**: F10 (or View + Menu on a controller) > PC Options now has an *FPS monitor* row, so the performance overlay can be turned on and off with a controller. It applies at once and is kept for the next start, like the launcher's *Performance overlay*.
- **PC menu with one press on a controller** *(opt-in, `R3_PAD_MENU_HOLD_MS=0`)*: View + Menu (Select + Start) opens the PC menu at the press instead of after 1.5 s. Default unchanged.
- **Faster when not aiming** *(`R3_DOF_OFF_NO_READBACK`, default on; `0` = old)*: the game's aim-blur job still runs every frame with the blur off, and its result is already replaced by the sharp image the PS3 shows. It no longer makes the renderer copy a 5.5 MB image back from the GPU each frame for it. Measured: 43.5 -> 47.4 fps at chapter 7 start, 43.8 -> 46.3 fps at lv3 checkpoint 6. The picture is unchanged.
- **Developer: exact hot instructions in the RSX sampler** *(opt-in, `RSX_HOST_SAMPLE_RAW=N` with `RSX_HOST_SAMPLE=1`)*: lists the N instructions the RSX thread spends most time on. No change for players. (A separate FIFO decode thread for the RSX was studied and not built: measured gain too small for the risk; see PERF_R23.md 12-17.)
- **Custom difficulty** *(opt-in, launcher: Advanced › Custom difficulty)*: enemy damage x0.5–x3, health pickups and ammo pickups x0.5–x2, on top of the difficulty picked in the game. They scale the game's own difficulty tables (36 enemy damage values, the health drop chance and the ammo pickup amount; `R3_DIFF_DAMAGE`, `R3_DIFF_HEALTHDROPS`, `R3_DIFF_AMMO`).
- **Test switch for black flashes on AMD GPUs** *(opt-in, `RSX_FP_SAFE=1`)*: 32-bit shader math and NaN / infinity clean-up of shader constants on every GPU, not only NVIDIA. Same frame rate on NVIDIA.
- **Longer-lasting bullet holes and scorch marks** *(opt-in, `R3_DECALS=2..8`, launcher: Graphics › PC remaster › Longer-lasting bullet holes)*: the game keeps at most 512 marks and each one fades after about 80 s. With x4 it keeps 2048 for about 5 minutes. Measured at Haven (holding fire for 30 s): the 98 marks were all gone after ~110 s before, and all still there at 150 s with x4. Same frame rate (60 fps at 1080p).
- **Free camera in photo mode** *(opt-in, `R3_FREECAM`, launcher: Photo mode free camera)*: press F7 and fly the camera around the frozen scene (WASD, Q / E, right mouse button + mouse or arrow keys to look, Shift fast, Ctrl slow), then F12 for the screenshot. The game's own camera is moved, so the world is drawn, culled and lit for the new view.
- **Discord status shows place names** *(opt-in, `R3_DISCORD`)*: *Haven, OK - Ridge*, *St. Louis, MO*, *Mt. Pleasant, PA*, *Graterford, PA*, *New York, NY - Terraformer* (from the game's own text) instead of the level folder name.
- **Fewer shader stutters with "Faster start: recent shaders first"** (`R3_PIPE_RECENT`): the list of recently used shaders was saved every 30 s, and the game ends without a final save, so shaders first used in the last half minute of a session were forgotten and froze the picture again (100-270 ms each) at the next start. It is now saved within 3 s. Measured (Haven, anti-aliasing off, two runs in a row): 15 -> 1 freezes, 1% low 5.6 -> 18.6 fps.
- **Higher frame rate in busy scenes (CPU limited)**: before a draw whose model is stored in several separate vertex blocks, the renderer copied all of its vertex data to the graphics card again, even when the same model with the same bytes was already copied earlier in the frame. It now checks the bytes and reuses the earlier copy. Haven / mine approach (lv3, cp 6) at 1080p DLSS: 41.9 -> 42.9 fps on average (3 runs off, 8 on; bench noise there is about 3 fps). Same picture (byte-for-byte check). `RSX_VTX_REUSE=0` = old.

- **Lens flares and the Chimera tower glare no longer flicker with DLSS / FSR / XeSS** (e.g. Haven, Junkyard Defense): the game's visibility check for a flare is a box of a few pixels, and it was shifted by the upscaler's sub-pixel jitter, so on 2 of every 18 frames it covered other pixels and the flare vanished for one frame (19 flickers in 8 s -> 0). The checks now stay put; light volumes keep their jitter (no light leaks), and objects pop no more than before. `RSX_AA_OCC_JITTER_PROBE=1` = old.
- **Benchmark shows the real frame rate**: *Run benchmark* timed the renderer internally while it measured, which slowed busy scenes down by up to a fifth (Resistance 3 New York at 1080p: 40 instead of 49 fps). It no longer does; the game itself was never affected. `R3_BENCH_PROF=1` = old.
- **Higher frame rate at 4K with DLSS (graphics card limited)**: the passes that steady the picture after the upscaler copied two full 4K surfaces back and forth twice and read every pixel's neighbourhood 25 times. They now skip the extra copies and share the reads: their graphics-card time per frame in New York (lv9) went from 13.7 to 7.9 ms, 22.6 -> 24.2 fps (+7%). Same picture. `RSX_AA_POST_FUSE=0` / `RSX_AA_PSTAB_TILE=0` = old.
- **Less renderer CPU time at high resolution (4K output)**: when the graphics card runs a few frames behind, more than 1792 visibility checks wait for their results, and the renderer then sent the command buffer to the card after every new check: about 180 extra sends per frame in New York Terraformer. It now sends once per 64 new checks: 199 -> 61 sends per frame, about 2 ms less renderer-thread time per frame; same results. Frame rate at 4K was limited by the graphics card in the test (21.7 -> 22.0 fps); slower CPUs gain more. `RSX_ZCULL_DEPTH_BATCH=0` = old.
- **Launcher responds faster (hovering and scrolling the settings pages)**: every repaint took 20-55 ms, most of it in copying the finished picture to the window with GDI+; long pages like Advanced and Saves & tools felt sluggish. The picture is now drawn into a Windows bitmap and copied with BitBlt: 5-7 ms per repaint, same picture. `LAUNCHER_FAST_PAINT=0` = old copy.
- AI world textures: `HDUIPack.exe --world [--level <name>]` upscales every level texture straight from the game files into `textures_hd\world\` (no playing needed; about 8 min per level on a modern GPU with `--model fast`). Turn on HD texture pack to use them.
- **Updates and rebuilds show a progress window instead of a console window** (Resistance3Port#54): *Update now* / Auto-install and the rebuild after a RecompLauncher update now run hidden behind one small window with a progress bar, the current step and the time left (download, install, then the build's own estimate). If something fails it says why, with *Open log*. `PORT_UPDATE_CONSOLE=1` = the old console window.
- **Japanese and Korean in Game language** (issue #25): the launcher list now offers Japanese (full Japanese voice-over and text from the disc) and Korean (Korean text, English speech).
- **Build no longer stops with "\Microsoft was unexpected at this time."** (issue #57 in the R1 repo): a folder in the Windows PATH written with quotes around it (e.g. `"C:\Program Files (x86)\..."`) broke the build-tools setup before anything compiled. The quotes are now removed for the build (Windows doesn't need them).
- **Updates through RecompLauncher now rebuild the game**: RecompLauncher installs the new files but only runs Setup on the first install, so after an update the old build kept running (e.g. 5.1 / 7.1 audio missing). Playing from RecompLauncher now checks the build against the version and, when they differ, builds the update first in a window (a few minutes, once per update; log: `logs\setup_script.log`).
- **No more weapon ghosting when turning (DLSS / FSR / XeSS and Frame Generation)**: the gun in your hands was given the world's camera motion, so every turn smeared it. It now counts as moving with the camera; `R3_DLSS_WEAPON_MV=0` = old.
- **Fewer motion holes on characters' boots and hands (Frame Generation)**: a re-skinned mesh whose vertex count changed between frames got only camera motion (small blue patches in the motion view, slight FG smearing on feet). When it stays in the same buffer, last frame's vertices are now read at the right offset; `RSX_DLSS_OBJMV_DEFORM_SUBRANGE=0` turns it off.
- **Less Frame Generation ghosting on animated characters**: characters and cloth the game re-skins every frame could be matched with another mesh's previous frame and got only camera motion, so FG smeared them (e.g. the soldiers in the Iceland VTOL). They now find their own previous frame (by matching vertex positions when several fit), and meshes that were paired with a look-alike now get their own motion; `RSX_DLSS_OBJMV_DEFORM_REPAIR=0` = old.
- **Dynamic resolution stays down on loading screens and menus**: the light loading and menu frames made it step back up to full resolution, then drop again as soon as play resumed (hitches and slow-motion feel). Only in-game frames count now; `RSX_DYN_RES_SCENE_ONLY=0` = old.

## 0.4.3-beta

Aim blur and flash fixes, the river boat crash fixed and fewer shader hitches.

- **The shared shader list is always used**: the option to turn it off is gone from the launcher, and an Off saved by an older version no longer counts. The list only holds shader identifiers; the shaders are built from your own game files.
- **Aim blur stays fast while moving, no more flicker or purple lines after aiming (#33)**: the game's aim blur job has a second form used while the camera moves (an extra pass that blurs by motion). The PC fast blur only knew the first form, so its checks failed whenever the player moved and those frames ran on the slow PS3 blur (low fps at New York, the blur flickering, purple lines after releasing aim). The PC fast blur now runs the same motion pass (CPU and GPU, matches the PS3 job's blur amount 99.9-100%), reads the depth buffer from the job's own list, ignores the job's non-blur entries and arms reliably: in the test run 0 aim frames on the PS3 path and no purple pixels (`R3_DOF_FAST_MOTION=0`, `R3_DOF_FAST_TYPECHECK=0`, `R3_DOF_FAST_CACHE_AIMWAIT=0`, `R3_DOF_INCONC_ROW=0` = old). A rare 1-second freeze while aiming (the RSX waiting for the blur job's signal it had already been given) is fixed too (`R3_SEMFIX_SRC_VAL=0` = old).
- **Magenta / green flashes over the screen fixed (#33)**: with an enemy or NPC close to the camera the game turns depth of field on and its blur job runs longer. The port let the GPU wait for that job only 8 ms; after one wait timed out, the GPU read the blur buffer while it still held raw lighting data (shown as magenta / green) and stayed one frame out of step with the job from then on. The short wait is now only used where a real dead-lock was seen, and the GPU keeps waiting while the job is running. Three test runs: no flashes, 17.2-17.4 fps instead of 15.4-15.8 and smoother 1% lows (`R3_SEMFIX_CIRC_SEED=77` / `R3_SEMFIX_BUSY_WAIT=0` = old).
- **No more single frames that jump back or zoom (#33)**: a few times per minute the depth-of-field image of the previous frame (~65 ms old) was shown for one frame, because the port missed the moment the blur job finished when the GPU picked up its result at that exact time. The finished image is now kept at the job's end every time: in three test runs 0 old frames instead of 1-4 per run (`R3_DOF_GUARD_PRESTORE=0` = old).
- **Developer fast boot goes straight to the chosen level (testing tool)**: `tools\fastboot.ps1 -Level haven:4` (or `lv<level>[:<checkpoint>]`) used to load the level the save was in when the save sat elsewhere, and sat through the boot disclaimers and every story movie. It now always starts the chosen level (the campaign lobby start is set like Load Level does), skips the boot disclaimer / install screens and, for direct starts, story movies and every menu (the campaign lobby is opened and Continue picked from code the moment the title appears, no Press START / Campaign menu): gameplay in ~33 s instead of ~110 s. Only active with `PORT_FAST_BOOT` / `PORT_BOOT_LEVEL`; `PORT_FAST_BOOT_PLATES=0` / `PORT_FAST_BOOT_CUTSCENES=0` = old.
- **Testing: skipping a movie with developer fast boot no longer opens the pause menu** (developer option): the skip press could still be held when the movie ended, so the first gameplay frame saw Start and paused. Start is now held released for 300 ms after a skipped movie (`PORT_SKIP_END_CLEAR=0` = old).
- **Scoping in no longer tears the picture or drops the frame rate (#61)**: with the Bullseye's scope (and other guns) the game adds extra blur to near objects. The PC fast aim blur did not draw it, failed its check against the game's blur and fell back to the slow PS3 blur, which showed torn bands and cost ~80 ms per frame. The fast blur now draws that near blur too (matches the game's to 99.7%), so it stays on (`R3_DOF_FAST_MASK=0` = old).
- **Crash on the Mississippi river boat level at high resolution fixed (#62)**: with a 1440p window the game draws at 275%; a GPU render target made at another scale could be reused and a copy then ran past the image edge, so the renderer stopped ("VKTexture.cpp:218 copy_image_to_buffer"). Such render targets are no longer reused and those copies stay inside the image (`RSX_SPLIT_SCALE_FIX=0` = old).
- **One driver crash no longer stops the shader preload for the whole session**: on a GTX 1080 (launcher report, same driver crash as #33) one crash while building shaders in parallel stopped the preload at 13%, and the game then stuttered ~250 times building the rest during play. After a crash shaders are already built one at a time, which ran without another crash, so the preload now carries on that way, skipping the crashing shader, and only stops after 3 crashes. The log no longer says "every cached pipeline is ready" when it stopped early (`PORT_PRELOAD_FAULT_LIMIT=1` = old).
- **Skipping the start-up shader compile no longer makes the game stutter, and a stray click no longer skips it**: a player's compile was skipped by a click half a second after the screen appeared (a double-clicked Play button or the click that focuses the window), and every shader not built yet was then built the moment it was first needed (~260 stalls up to 1.3 s on an RX 7900 XTX). Clicks and keys now count only after the screen has been up 2 s, the click that brings the window to the front doesn't count, and after a skip the rest are built on background threads while you play, as the screen says (`PORT_SPLASH_SKIP_GUARD_MS=0` / `PORT_PRELOAD_SKIP_BG=0` = old).
- **Fewer shader hitches on a first visit**: the shared shader list (`tools\pipeline_seed.bin`) grew from 1,500 to 1,782 pipelines. All 11 campaign levels were played from every checkpoint with recording on, and 282 pipelines the list did not have yet were added (most in Haven, the river boat, Mt. Pleasant and New York). Only shader hashes and render state, no game data.

## 0.4.2-beta

Every game language on every disc, sharper DLSS at reduced render scale, no more slow motion at high frame-rate targets, and new launcher extras.

- **Fewer false antivirus alarms**: the small helper that fixes files dated in the future before a build (zip time zones) was a PowerShell script, and Kaspersky's heuristics took it for a malware trick (it changes file times), which also flagged the release zip on VirusTotal and in RecompLauncher. It is now a CMake script (`tools\fix_timestamps.cmake`) doing exactly the same.
- **Skipping the shader preload no longer looks frozen**: a click / Esc / Space on the shader screen stopped compiling but not the loading step before it, so the screen stood still for ~18 s while the rest of the cache loaded. The skip now stops loading too and the game goes on in under a second; skipped shaders build on demand in play, as before. `R2_PRELOAD_SKIP_LOAD=0` = old.
- **Accurate SPU maths costs less (from the Resistance 1 port, #53)**: the *SPU extended-range floats* fix took its slow, exact path whenever a value was the largest normal float, which games use as a "very far away" value; in Resistance 1 that was ~14% of every SPU thread. Now only real extended-range values and overflows take it, with bit-for-bit identical results (checked on 27 million edge cases). `PS3_SPU_ACCURATE_XFLOAT=0` = clamp, as before.
- **Game language works on every disc** (issue #59, thanks Haldrey2000): the US disc only lets the game use English, French or Spanish and silently switched any other language (e.g. Italian) back to English, although every language's text is on the disc. The port now skips that check, so the launcher's *Game language* (or Windows' language on *Auto*) is used on any disc. `R3_LANG_ANY_SKU=0` = old.
- **Fixed DLSS / frame generation ghosting at reduced render scale**: with a render scale below 100% (e.g. DLSS Performance), the upscaler never recognised the end of the scene (the gun's few depth-writing draws at the end of the material pass hid it), so DLSS threw its history away every frame, jitter stayed off, and the HUD and post effects were drawn at the low resolution too. Now the history is kept (0 resets in the benchmark, every frame jittered) with frame generation on or off. Measured: the game's motion vectors and camera match the real image motion within 1-2 px. The frame rate can be a little lower than before, because DLSS and the full-resolution HUD / effects now really run every frame. `RSX_AA_MAT_DW_TAIL=0` = old.
- **Taskbar progress**: while the launcher builds shaders or the HD UI pack, its taskbar button shows the progress too, so you can see it from another window.
- **Bug reports include launcher settings**: the "Make bug report" zip now also has settings.ini, so I can see every launcher option you picked.
- **Sound fades when you alt-tab**: when the game mutes in the background it now fades out and back in over 150 ms instead of cutting (`PORT_AUDIO_FADE=0` = old).
- **Soften high sounds (accessibility, off by default)**: Audio › PC remaster › *Soften high sounds* gently cuts sharp high sounds (above 8 kHz or 5 kHz) for tinnitus or sensitive hearing.
- **Dynamic resolution in the launcher (experimental, off by default)**: Graphics › Resolution › *Dynamic resolution* lowers the render resolution in heavy scenes to hold your *Frame rate* setting and raises it again when the GPU has room; *Dynamic resolution: lowest* sets how far (50 / 67 / 75% of your render resolution). The garbled (rainbow) frame each switch used to show is no longer displayed. Effects (smoke, glow, post-processing) are lowered first, in two steps, before the scene resolution drops.
- **Fixed slow motion when the frame rate falls under half the target**: with a high *Frame rate* setting (e.g. 144 or 240) in a heavy scene running at 30-45 fps, the whole game ran at 25-40% speed. It now stays at real time down to 10 fps. It aims for at most your screen's refresh rate and at most 72 fps (`RSX_DYN_RES_MAX_FPS`), so a high or uncapped *Frame rate* no longer drags the picture down to the floor at 80+ fps (benchmark at 240: lowest step 300% instead of 200%), and a loading stall never counts as a heavy scene.
- **CACAO now replaces the game's AO reliably** (issue #45): at 60 fps the detection of the game's AO chain restarted every other frame, so CACAO often never took over and the game's own slowly fading AO stayed. It now takes over within a few frames and stays.
- **Last weapon key**: a new *Last weapon* row on the Controls page (Weapon keys) swaps back to the weapon you held before. No key by default; pick one there.
- **Settings share code** (launcher, Extras page): *Copy settings code* puts every option you changed on the clipboard as one line of text, to post for others or use on another PC; *Paste settings code* applies one (only the options in the code change, `settings.ini` is backed up first). Your monitor, language, save and game folders are never included.
- **Add to Steam** (launcher, Extras page): adds the game to your Steam library as a non-Steam game, with the game's own PS3 artwork as the library picture and background, so it starts from Steam, Big Picture or Steam Input. Close Steam first; Steam's list is backed up (`shortcuts.vdf.bak_port`) and is left alone if it can't be read. Windows only (on Linux / Steam Deck add it by hand, see INSTALL).

## 0.4.1-beta

A small hotfix and extras update.

- **Compendium**: Setup now builds a local page of the game's weapons, enemies and intel (text, pictures and stats) from *your own* game files. Open it from the launcher's new **Extras** page. Nothing from the game is shipped or downloaded.
- **Fast Intro mod (optional, thanks to its contributor)**: a reversible way to shorten the opening; see docs/FAST_INTRO.md.
- **Clearer Setup**: the first-install time estimate now depends on your CPU, and Setup prints it at the start.
- **Fewer antivirus false alarms**: developer-only scripts are no longer in the player zip, and the launcher and installer now carry proper version information.

## 0.4.0-beta

The biggest update so far: about 550 changes since 0.3.2-beta. Faster in busy scenes, sharper, more accurate to the
PS3, many freezes and visual bugs fixed, and a set of optional "PC remaster" extras.

### Highlights

- **Faster in heavy fights:** the game and the renderer now work on frames at the same time (about 20% faster in busy scenes), plus many smaller speed-ups.
- **Fewer shader stutters on first play:** a shared shader list, collected by testers across every chapter, is compiled before you play.
- **Sharper picture:** the 3D scene now really uses the full render resolution you pick.
- **Closer to the PS3:** the most accurate graphics settings are now the default, and the game's maths matches the PS3 more exactly.
- **Many freezes and crashes fixed:** the root cause of the Haven / St. Louis "job 403" freezes, the Mississippi chapter-end freeze, a crash in fights at high frame rates and a renderer crash while walking.
- **Visual fixes:** Capelli's rainbow neck, green surfaces with anti-aliasing off, grass drawn as squares, dark bodies, flickering lens flares and black frames when aiming.
- **New optional PC remaster extras (all off by default):** motion blur, HD texture-pack support (for modder-made packs), colour grading, headphone 3D audio, Sixaxis motion and DualSense adaptive triggers.
- **New launcher tools:** verify your game files, and export the shaders your game found to help everyone.
- **New launcher look and automatic updates:** a Home page with a big Play button, no test or debug options, and updates install automatically by default (Notify or Off in the launcher).
- **Debug traces off:** leftover diagnostic tracing (physics DMA trace) no longer runs during normal play.

### Performance

- Game and renderer frames overlap: busy scenes went from 41 to 32 ms per frame in a test run.
- Reused picture copies: about 85% of the copies at 4K are skipped (35 → 42 fps in a test).
- Renderer helper threads are on by default, with less waiting between them.
- Many small renderer savings per draw (texture and shader lookups, DLSS/FSR bookkeeping, fewer render pass breaks).
- Faster processor jobs at 60 fps: more of the game's SPU jobs run as native PC code (same results).
- Faster collision queries, and jobs wake up as soon as the data they wait for is ready.
- Less idle spinning and no audio stutter on 4-core CPUs (issue #33).
- Better thread priorities for the main game thread and the graphics helpers.
- Cheaper game locks, shorter pauses at level start and fewer hangs at level changes (from upstream ps3recomp).
- Newer Windows memory allocator (segment heap) for the game.
- Fewer hitches when video memory is full.
- Effect passes and texture converters are prepared at start-up, so the first frames don't hitch.
- Shader freezes during play are capped per frame, and fewer duplicate shaders are built.
- The driver's shader cache is saved during play, not only at exit.
- Haven: no more 0.3-5 second freezes when first entering an area.
- Aim blur: the default "PC fast" blur is back (no stalls); the "PS3 exact" blur is faster on 8+ thread CPUs.
- Laptops with two GPUs now use the fast (dedicated) one.
- The build's profile-guided optimisation was retrained on a full nine-level playthrough.

### Graphics & DLSS/FSR

- The 3D scene uses the full chosen render resolution (sharper at higher resolutions; costs more GPU time).
- RPCS3's most accurate graphics settings are now the default.
- CPU and SPU maths round like a PS3 (more exact physics, animation and effects).
- Visibility counts and texture detail levels match the PS3, also with DLSS / FSR / XeSS.
- Frame Generation: fixes ported from the Resistance 2 port for doors, foliage, grass, the weapon and arms, and same-type enemies.
- Frame Generation: waits for a steady frame rate after loading, no double image across camera cuts, and a tip when the real frame rate is too low.
- Frame Generation: switched off while the window is rebuilt, and keeps V-Sync when the driver reports it late.
- DLSS keeps running over short full-resolution scenes (no hitch in New York and the mine).
- No hitch when a notification or overlay appears.
- NVIDIA Reflex latency is shown in the F3 overlay.
- Fixes from RPCS3 for shader flow control, 3D texture scale, depth copies and visibility checks.

### Fixes

**Visual**

- Capelli's rainbow / purple neck in close-ups (issue #43), including with anti-aliasing off.
- Green roofs, walls and poles with anti-aliasing off (issue #48).
- Grass near the camera drawn as solid squares.
- Dead bodies and the gun nearly black in sunlight with Effects resolution Full (issue #41).
- Black rectangle in an explosion, black blocks from effects, and objects popping in and out.
- Black or purple-speckled screen when aiming down sights or firing while aiming.
- Lens flares and light glows flickering, pulsing or flashing for a frame.
- Distant textures, walls and tree shadows flickering.
- Black lines on the ground above 1x render resolution.
- Video memory growing at high render resolutions.

**Crashes and freezes**

- Root cause of the job 403 freezes (Death Squad ladder, Haven #42, end of Haven, St. Louis).
- Black-screen freeze at the end of the Mississippi river chapter (issue #33).
- "Internal error" crash in fights at higher frame rates.
- Renderer crash (stack overflow) while walking (issue #50).
- Crash when video memory runs low, and a rare permanent freeze of the renderer.
- After a graphics driver fault, shaders are compiled one at a time (no more hang at the shader preload; issue #33).

**Gameplay**

- Vehicles bounce and debris falls at the right speed above 30 fps.
- Steady 30 fps on 60 Hz screens when 60 can't be held.
- Split-screen: the mouse moves only the keyboard player's view (issue #49).
- *Unlock all chapters and extras* now matches RPCS3's "Unlock All Store Items" patch.

### Remaster options (all opt-in)

Everything here is **off by default**, so the game looks and sounds like the PS3 until you turn it on.

- Motion blur (before the HUD, using the DLSS motion data).
- HD texture-pack support: loads modder-made textures from a `textures_hd` folder (no pack is included yet).
- Colour grading with `.cube` LUT files (`luts` folder).
- Headphone 3D audio (Windows Spatial Sound).
- Full dynamic range (skip the port's loudness limiter).
- Sixaxis motion and DualSense adaptive triggers.
- Handheld 800p preset.
- Remaster rows and an "Original PS3 look" switch in the F10 menu.
- Benchmark run folder with screenshots, and a tool to compare two runs.
- Experimental: water reflections, soft shadows, steadier FSR smoke and sparks, dynamic resolution.

### Controls & audio

- Modern (round) aiming for controllers.
- DualSense / DSX works when the game is started from Steam (issue #55).
- Smooth loudness limiter: no more audio crackle.
- No Sticky Keys pop-up during play, and Alt no longer opens the window menu.
- Minimizing pauses the game; restoring is instant.
- Option to let the PC go to sleep during play (it stays awake by default).

### Launcher & setup

- Testing and diagnostic options are no longer shown: every new fix is on, every log is off. Testers can still set any switch in a `user.bat` next to `run.bat` (see [SETTINGS.md](SETTINGS.md)).
- *Saves & tools › Verify game files* (read-only check of your game copy).
- *Saves & tools › Export discovered shader pipelines*.
- Setup no longer stops with "README.port.md not uptodate".
- The frame-time report ignores the shader preload, loading screens and menus, and is written on every exit.

### Shaders (shared shader list and shaderscan)

- A **shared shader list** (`tools\pipeline_seed.bin`, about 1,500 pipelines) is preloaded at start-up, so first visits stutter less.
- It holds only shader identifiers and render settings: no shader code and no game data. The shaders come from your own game files.
- The list was built from testers' full playthroughs of all nine levels.
- **shaderscan** (downloaded by Setup) reads every shader from your own game files on the first Play.
- You can help: *Saves & tools › Export discovered shader pipelines* writes a small file to send in. Nothing is uploaded.
- More in [SHADERS.md](SHADERS.md).

### For testers / technical

- This update regenerates the PowerPC game code once (`tools/hooks/r3.json` changed): 10-25 minutes before the build starts.
- New defaults: `R3_FRAME_LABEL_FAST`, `RSX_FB_COPY_REUSE`, `RSX_HELPER_THREADS`, `R3_RES_SCENE_FIT`, `RSX_ACC_BUFFERS`, `RSX_STRICT`, `RSX_SHADER_PRECISION`, `R3_SPU_FAST`, `RSX_ZCULL_SLOTS`, `RSX_AA_MODE_HOLD`, `PORT_PACING_REFRESH_TOL`, `RSX_MIN_PAUSE`, `WIN_ALT_MENU_FIX`, `WIN_ACCESS_HOTKEYS_FIX`.
- Remaster switches: `PORT_MBLUR`, `R3_LUT` / `R3_LUT_MIX`, `PAD_SIXAXIS`, `PAD_ADAPTIVE_TRIGGERS`, `PORT_SPATIAL_AUDIO`, `PORT_AUDIO_FULL_RANGE`.
- Shaders: `PORT_SHADER_SEED`, `PORT_SHADER_SEED_FILE`, `PORT_SHADER_RECORD`; `scripts\make_shader_seed.ps1`, `scripts\export_pipeline_seed.ps1 -Merge -ScanManifest`.
- Opt-in test switches: `RSX_DYN_RES` (dynamic resolution), `R3_PIPE_DYN_STATE`, `R3_PIPE_RECENT`, `R3_PIPE_COLD_SKIP`, `RSX_NULL_FS`, `R3_OCC_NOWAIT`.
- One-switch performance report: `PORT_PERF_DIAG=1`. Diagnostics stay off by default (`PORT_DIAG=1` turns them on).
- Native renderer groundwork (`R3_NATIVE`): experimental, off by default, nothing changes on screen.
- Full details of every change: [RELEASE_HISTORY.md](RELEASE_HISTORY.md#unreleased-after-032-beta) and [SETTINGS.md](SETTINGS.md).

## Older versions

0.3.2-beta, 0.3.1-beta, 0.3.0-beta and the 0.2.x betas: see [RELEASE_HISTORY.md](RELEASE_HISTORY.md#032-beta-2026-11-28).
