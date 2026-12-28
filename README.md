# Retro16

Experimental iOS camera tweak targeting **iPhone SE 2 (`iPhone12,8`) on iOS 15.1 (`19B74`) under Dopamine rootless with ElleKit**. It attempts to reproduce a 2016-era iPhone 8 / iOS 10 photographic look by combining ISP preference overrides, a post-capture pixel grade, and camera metadata spoofing.

**Scope and maturity:** this is a device- and version-specific prototype. It is not a portable tweak, not a faithful reproduction of iPhone 8 output, and not production-ready. See [Known limitations](#known-limitations) before use.

## Design

1. **ISP preference injection (`applecamerad`).** `H10ISP.mediacapture` resolves tuning keys through `H10ISPGetCFPreferenceNumber` → `CFPreferencesCopyValue` in the `com.apple.coremedia` domain. Retro16 writes `DefaultFusionMode=0` and `Cam0HRLTM=0` (and optionally `EnableLTMLuts`, `EnableLTMStaticCLUT`, `EnableLocalHist`) to suppress Deep Fusion and A13 local tone mapping. Original values are snapshotted to `com.wave.retro16.ispbackup` and restored when the tweak is disabled.
2. **Still-image grading (`Camera`).** Hooks `AVCapturePhoto -fileDataRepresentation`, decodes the source image, applies a 2016-style grade (lifted shadows, soft S-curve, warmth, slight softness, fine grain via CoreImage), and re-encodes to the original UTI (HEIC or JPEG) with the source Exif/TIFF properties preserved. RAW captures are skipped.
3. **Video grading (`Camera`, `mediaserverd`).** Hooks `AVCaptureMovieFileOutput -finishRecordingToOutputFileAtURL:...`; reads the finished `.MOV` through `AVAssetReader`, grades decoded `420f` Y/Cb/Cr planes with 256-entry LUTs plus grain into a fresh `CVPixelBufferPool` buffer, re-encodes via `AVAssetWriterInputPixelBufferAdaptor`, and passes audio through. The graded file is written to the process's `TMPDIR` and handed to the original completion delegate for import into Photos.
4. **Metadata spoofing (optional, on by default).** Replaces `Model`, `HostComputer`, and `LensModel` on stills and `com.apple.quicktime.model` on videos with iPhone 8 values, leaving exposure, date, GPS, and `Make` intact.
5. **Settings.** `com.wave.retro16` preferences are mirrored from `/var/mobile/Library/Preferences/` to `/var/jb/Library/Preferences/` so the sandboxed `Camera` process can read them. A PreferenceLoader bundle (`Retro16Settings.bundle`) exposes toggles and sliders for look strength, warmth, grain, and JPEG quality. Changes require closing and reopening Camera.

## Verified behavior

Observed on the target device during development:

- Still grading executed on tested builds (`AVCapturePhoto -fileDataRepresentation` re-encoded with Exif preserved and a matching output byte count).
- Video grading executed on tested builds (300+ frames graded, `AVAssetWriter` finished with `status=2`, visually clean frames).
- `com.apple.coremedia` preference writes and backup/restore on toggle-off worked.
- Settings pane rendering and final-state photo saving are **unresolved defects**; see below.

## Known limitations

- **Hardware ceiling.** The iPhone 8 (`H10`/A11) and SE 2 (`H13`/A13) use different sensors, lenses, and ISP firmware. `adc-nike-d20.im4p` cannot be flashed onto an A13 SoC. The grade is a hand-authored approximation, not measured H9 tone-mapping data. Genuine iPhone 8 rear/front setfiles (`isp-set-5221_02`, `isp-set-9251_02`) were recovered from the public iOS 14.5 dyld shared cache for research; their fixed-point LTM/CCM blocks are not decoded into the tweak.
- **Settings pane is unreliable.** Depending on the build it crashes on open or renders an empty list; the PreferenceLoader bundle is present but not consistently functional.
- **Photo saving regressed in the final state.** Captures failed to appear in Photos with the tweak disabled as well, so the cause is not localized to Retro16's hooks. Do not rely on this tweak for daily photography.
- **Live preview is ungraded.** Only saved stills and finished videos are processed; `AVCaptureVideoPreviewLayer` and third-party `AVCaptureVideoDataOutput` consumers are not covered.
- **Fragile ABI assumptions.** arm64e Objective-C calling conventions and private CoreFoundation/CoreMedia symbol addresses are hardcoded in the on-device build. Other iOS versions or devices are unsupported.
- **Two build paths.** `Retro16/retro16_ondevice.c` is the source actually compiled on-device with `clang-16` and signed with `ldid -S`. The Theos project (`Makefile`, `Tweak.xm`, `RetroGrade.m`, `RetroISP.m`) is an unfinished parallel implementation and has not been built in this repository.

## Repository contents

- `Retro16/` — tweak sources (on-device C implementation, Theos project, Settings bundle, icons, filter plists).
- `work/*.py` — research scripts for carving setfiles from dyld shared caches, inspecting Mach-O sections, and enumerating ISP preference keys. Apple IPSWs, firmware blobs, and test media are deliberately excluded.

## License

AGPL-3.0 — see `LICENSE`. Apple's SDK, headers, runtime libraries, and firmware are not included and remain the property of Apple Inc.
