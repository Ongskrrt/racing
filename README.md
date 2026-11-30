# RaceParts C + SDL2 Android APK project

This is a C-based SDL2 Android project intended to build an APK with GitHub Actions. The app interface, event handling, parts list, category filtering, quantities and cart total are implemented in C.


## Build
1. Upload this folder to the root of your GitHub repository (including `.github/workflows`).
2. Open the **Actions** tab. The workflow `Build RaceParts SDL2 APK` runs on push or manually.
3. Download the `RaceParts-SDL2-debug-apk` artifact from the completed workflow.


The workflow uses the SDL2 Android project template from the SDL2 source repository. Build has not been tested in this local environment.
