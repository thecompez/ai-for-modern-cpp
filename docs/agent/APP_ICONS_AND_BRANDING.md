# Cross-Platform Application Icons And Branding

Use this guide when a project creates, replaces, generates, packages, or reviews
an application icon, launcher icon, bundle icon, desktop-entry icon, store icon,
or in-application brand mark. Canonical rules: `APP-*`, plus `INI-*`,
`ARC-*`, `PLT-*`, `GUI-017`, `GUI-018`, `GUI-026`, `GUI-030`, `BLD-003`,
`TST-007`, `VER-008`, and `VER-010`.

Primary platform references:

- Apple app icons:
  https://developer.apple.com/design/human-interface-guidelines/app-icons/
- Apple Icon Composer:
  https://developer.apple.com/icon-composer/
- Xcode layered icon integration and OS-specific rendering:
  https://developer.apple.com/documentation/xcode/creating-your-app-icon-using-icon-composer
- Android adaptive icons:
  https://developer.android.com/develop/ui/compose/system/icon_design_adaptive
- Android icon generation:
  https://developer.android.com/studio/write/create-app-icons
- Google Play preview assets:
  https://support.google.com/googleplay/android-developer/answer/9866151
- Windows app-icon construction:
  https://learn.microsoft.com/windows/apps/design/iconography/app-icon-construction
- freedesktop.org Icon Theme Specification:
  https://specifications.freedesktop.org/icon-theme/latest/
- Desktop Entry Specification:
  https://specifications.freedesktop.org/desktop-entry/latest/
- Web Application Manifest (check document maturity and browser support):
  https://www.w3.org/TR/appmanifest/
- Browser manifest icon reference:
  https://developer.mozilla.org/en-US/docs/Web/Progressive_web_apps/Manifest/Reference/icons
- Qt Android application icon property:
  https://doc.qt.io/qt-6/cmake-target-property-qt-android-app-icon.html
- Qt iOS platform notes:
  https://doc.qt.io/qt-6/ios-platform-notes.html

The goal is one recognizable product identity expressed through native platform
artifacts. It is not one raster file copied unchanged into every platform.

This guide interprets the short `APP-*` rules. It does not authorize an agent to
create branding before the project-name and identity gate has passed, and it does
not replace the platform vendor documentation for a selected SDK or packaging
model.

## Required Branding Pass

Before generating files or editing CMake, record:

```text
Approved product name:
Canonical brand-mark source:
Apple-specific icon composition, if supplied:
Non-Apple icon composition, if supplied:
In-application mark source:
Supported platforms and distribution channels:
Minimum and current supported OS/browser versions:
Actual SDK, Qt, build and asset compiler versions:
Official source URLs, review date, release versus preview status:
Packaging model per platform:
Light, dark, clear, tinted, and monochrome requirements:
Smallest rendered context per platform:
Generation tool and deterministic command:
Verification devices, emulators, masks, and desktop environments:
```

Do not invent branding while `INI-001` through `INI-003` are unresolved. A
placeholder such as `MyApp` is documentation syntax, not permission to create a
real product identity.

### Platform Requirement Refresh

Treat platform rules as versioned external contracts, not permanent dimensions
or a mandate to upgrade a product's minimum OS. Check official documentation
at each relevant icon or packaging change, and when the SDK, supported OS,
browser or distribution policy changes. Record per-platform requirements and
observed tool versions alongside the assets. For unavailable documentation or
SDKs, retain compatible verified evidence, identify the gap and do not claim
current compliance. Do not silently introduce new channels or support targets.

## Asset Ownership Model

Treat the brand mark, platform icon compositions, generated native files, and
in-application logos as different responsibilities.

```text
resources/
  branding/
    source/
      brand-mark.svg
      brand-mark.png
      app-icon-apple-1024.png
      app-icon-platform-1024.png
    generated/
      windows/
      macos/
      linux/
      android/
      ios/
      web/
ui/
  assets/
    brand/
      app-mark.svg
      app-mark-128.png
      app-mark-256.png
      app-mark-512.png
tools/
  generate_app_icons.cpp
  verify_app_icons.cpp
```

Projects may use a smaller structure when fewer surfaces exist, but they must
preserve these ownership boundaries:

- `source/` contains human-approved masters and is never overwritten by a
  generator.
- `generated/` contains deterministic platform artifacts and is never hand
  edited.
- `ui/assets/brand/` contains the mark rendered inside the application. It is
  not implicitly the same file as a launcher or store icon.
- Native packaging files belong to the target or platform package, not the QML
  module namespace.

Do not put every image into a generic `assets/`, `misc/`, or `icons/` dumping
bucket without ownership or generation provenance.

## Canonical Source Contract

- Prefer vector artwork for the canonical mark when gradients and effects remain
  faithfully representable; otherwise use a lossless high-resolution PNG.
- Keep at least one 1024 by 1024 source for square app-icon compositions.
- Do not upscale a smaller raster and call it a master.
- Preserve aspect ratio and optical center. Geometric centering alone may be
  insufficient for asymmetric marks.
- Keep text out of the icon unless it is essential to the brand. The application
  name is already shown near the icon in many system surfaces.
- Keep critical details thick and simple enough to survive the smallest required
  context.
- Record the intended color space. Use sRGB as the portable default unless a
  platform-specific wide-gamut path is deliberately verified.
- Do not silently recolor, reshape, add a plate, add a shadow, or crop an
  approved source. Platform adaptation must be explicit and reviewable.

## One Identity, Multiple Compositions

A product may have:

1. one canonical mark;
2. an Apple-specific app-icon composition;
3. a non-Apple composition for Windows, Linux, and Android;
4. a simplified monochrome mark;
5. a separate in-application mark.

These variations must preserve the same recognizable core shape and color
identity. They may change padding, background treatment, depth, masking
assumptions, and layer structure to match the platform.

Do not use a precomposed Apple rounded-square icon as the Android adaptive
foreground. Do not apply another rounded mask to an Apple composition that
already includes an approved plate. Double masking produces cramped artwork,
jagged corners, or an unintended dark ring.

## Apple Platforms

### iOS And iPadOS

Current Apple icon workflows support a layered 1024 by 1024 design across iOS,
iPadOS, and macOS. Prefer Icon Composer when the selected Xcode and deployment
path support it. Preserve a compatibility asset-catalog path when the project
must build with an older Apple toolchain.

- Supply square, unmasked layers; the system applies the final rounded shape.
- Keep the background full-bleed and opaque.
- Keep primary content centered and away from masked corners.
- Prefer clearly defined foreground edges. Soft feathered boundaries can render
  poorly with system-generated highlights and shadows.
- Preserve core visual features across default, dark, clear, tinted, and mono
  appearances. Do not swap the identity between variants.
- Prefer vector layers when possible; use lossless PNG for raster artwork.
- Do not bake a second rounded rectangle into layers intended for system masking.
- Verify the archived product and, when App Store delivery is claimed, the
  applicable store validation result rather than only checking source images.

### Liquid Glass And Versioned Appearance Support

For the modern Apple path, author and save the actual `.icon` document with
Icon Composer and integrate it through a supported Xcode/asset compiler path.
A directory of SVG layers or a marketing PNG is not an authored `.icon`.
Use separated unmasked artwork with explicit groups, controlled material,
opacity and appearance overrides. Keep the system responsible for final masks,
lighting, shadows and refraction; preserve approved brand geometry and contrast.
Preview default/light, dark, clear and tinted variants (including light/dark
subvariants where supported). As of 2026-12-17, Apple documents OS 27-specific
refraction and specular-highlight behavior; compare OS 26 and 27 renderings
where both are supported, rather than assuming identical material output.
For older deployments, prefer the compatibility renditions generated by Xcode
when supported; maintain a separate asset catalog or ICNS path only for an
explicitly selected compatible build workflow. Do not register competing app
icon sources in one target. Check the installed bundle/archive, actual system
appearance and deployment fallback. Missing Apple tooling is NOT VERIFIED,
not an invitation to synthesize undocumented Icon Composer metadata.

Preferred modern source shape:

```text
resources/branding/generated/ios/MyApp.icon
```

Compatibility asset-catalog shape:

```text
resources/branding/generated/ios/Assets.xcassets/
  AppIcon.appiconset/
    Contents.json
    AppIcon-1024.png
    ...
```

Example compatibility CMake shape:

```cmake
if(IOS)
    set(appIconCatalog
        "${CMAKE_CURRENT_SOURCE_DIR}/resources/branding/generated/ios/Assets.xcassets"
    )
    target_sources(MyApp PRIVATE "${appIconCatalog}")
    set_source_files_properties(
        "${appIconCatalog}"
        PROPERTIES MACOSX_PACKAGE_LOCATION Resources
    )
    set_target_properties(MyApp PROPERTIES
        XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME AppIcon
    )
endif()
```

Do not edit the generated Xcode project as the source of truth.

### macOS

- Use the approved Apple composition when the product provides one.
- Prefer the same layered Apple source used for iOS when the current Xcode path
  supports it.
- For a traditional Qt bundle or compatibility build, generate a valid
  multi-representation `.icns` file.
- Do not add another rounded rectangle, shadow, highlight, or glossy plate around
  an icon that already contains the approved Apple composition.
- For a packaged macOS app, let the bundle own the application icon. Shared Qt
  startup code must not call `QGuiApplication::setWindowIcon()` with a window
  icon or in-app logo on this path: Qt's Cocoa backend uses it to set the native
  application icon, overriding the bundle artwork. Keep runtime window-icon
  defaults only on targets that need them.
- Inspect Dock, Finder, Launchpad, Spotlight, application switcher, and About at
  normal and Retina scale.

Qt/CMake compatibility shape:

```cmake
if(APPLE AND NOT IOS)
    set(macAppIcon
        "${CMAKE_CURRENT_SOURCE_DIR}/resources/branding/generated/macos/MyApp.icns"
    )
    set_source_files_properties(
        "${macAppIcon}"
        PROPERTIES MACOSX_PACKAGE_LOCATION Resources
    )
    target_sources(MyApp PRIVATE "${macAppIcon}")
    set_target_properties(MyApp PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_ICON_FILE "MyApp.icns"
    )
endif()
```

The source file must be added to the target. Setting only
`MACOSX_BUNDLE_ICON_FILE` does not package an arbitrary source path.

## Android

Android launcher artwork is a layered, masked system resource, not a normal
square bitmap.

### Adaptive Icon Contract

- Define separate foreground and background layers.
- Size each layer to 108 by 108 dp.
- Keep critical foreground content inside the centered 66 by 66 dp safe zone.
- Keep meaningful logo content between 48 by 48 dp and 66 by 66 dp unless real
  mask previews justify a smaller optical size.
- Reserve the outer 18 dp on every side for OEM masking and visual effects.
- Do not put a circular, squircle, rounded-square, or shadow mask around the
  adaptive foreground.
- Prefer vector foreground artwork when the mark can be represented faithfully.
- Provide a monochrome layer for themed icons when the supported Android range
  uses it.
- Preview at least circle, squircle, rounded square, and an aggressive OEM mask.
- Check the compile/minimum SDK and XML version qualifiers: adaptive support
  starts at API 26 and authored themed icon support at API 33, subject to launcher
  behavior. Validate older resource selection as well as current launchers.
- Android 16 QPR2 introduced automatic tinting when an authored themed icon is
  missing and additional user-selected shapes. Prefer approved monochrome artwork
  to preserve brand legibility; automatic tinting is not authored verification.
- For requested notifications, use separate platform-compatible alpha/silhouette
  glyphs; do not reuse the full-color launcher icon. For Google Play, validate
  the distinct 512px listing asset against current store size, encoding, color
  and mask/shadow requirements. Store submission is a separate evidence stage.

A mark that touches the visible boundary in App info or the launcher is not
fixed by adding another circle. Reduce the foreground scale and restore
transparent breathing room inside the 108 dp layer.

### Legacy And Round Icons

- Generate legacy density-specific PNGs separately from adaptive layers.
- Preserve optical padding; do not simply flatten a full-size adaptive preview.
- Provide `android:roundIcon` only when the project deliberately supplies and
  verifies a round resource.
- A round legacy icon may use transparent corners, but its central composition
  still needs breathing room.
- Verify `mdpi`, `hdpi`, `xhdpi`, `xxhdpi`, and `xxxhdpi` outputs when those
  buckets are generated.

Recommended package shape:

```text
android/res/
  mipmap-mdpi/ic_launcher.png
  mipmap-hdpi/ic_launcher.png
  mipmap-xhdpi/ic_launcher.png
  mipmap-xxhdpi/ic_launcher.png
  mipmap-xxxhdpi/ic_launcher.png
  mipmap-anydpi-v26/ic_launcher.xml
  mipmap-anydpi-v26/ic_launcher_round.xml
  drawable/ic_launcher_foreground.xml
  drawable/ic_launcher_monochrome.xml
  values/ic_launcher_background.xml
```

Qt 6.9 or newer target-local shape:

```cmake
if(ANDROID)
    set_target_properties(MyApp PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR
            "${CMAKE_CURRENT_SOURCE_DIR}/resources/branding/generated/android"
        QT_ANDROID_APP_ICON "@mipmap/ic_launcher"
    )
endif()
```

For an older Qt version or custom manifest, preserve the same resource contract
through the managed `AndroidManifest.xml`. Do not define conflicting icon names
in Qt-generated and custom manifests.

## Windows

### Win32 Desktop Contract

- Produce a multi-representation `.ico` file.
- Include at least 16, 24, 32, 48, and 256 pixel representations.
- Include 20, 30, 36, 40, 60, 64, 72, 80, 96, and 128 pixel variants when the
  selected packaging model and generator support them reliably.
- Use 32-bit color with alpha. The 256 pixel representation may use PNG
  compression inside the ICO container.
- Tune small sizes deliberately. A 16 pixel image may need simplified detail and
  optical adjustment rather than a blind downscale.
- Prefer a transparent background unless the approved identity requires a plate;
  verify light and dark system themes either way.

Resource shape:

```rc
IDI_APP_ICON ICON "resources/branding/generated/windows/MyApp.ico"
```

```cmake
if(WIN32)
    target_sources(MyApp PRIVATE
        resources/branding/generated/windows/MyApp.rc
    )
endif()
```

For MSIX or Windows App SDK packaging, generate the package asset family required
by that packaging model in addition to the Win32 ICO. The ICO alone does not
populate every package, Store, or tile surface.

For MSIX, derive the required asset families from the selected manifest and
current Microsoft documentation. Validate scale qualifiers (including high DPI),
target-size resources, unplated and light/dark variants where supported, resource
naming and resolution in the packaged app. Check contrast and avoid unexpected
backplates. Use supported Microsoft tools when available; validate the actual
package, rather than treating a directory of PNGs as a complete MSIX package.

Verify title bar, taskbar, Start, Search, Explorer, Alt+Tab, shortcuts, and the
installed-app surface at multiple display scale factors.

## Linux Desktops

- Install application icons into the `hicolor` fallback theme.
- Provide a scalable SVG under `hicolor/scalable/apps` when the artwork is safe
  to render as SVG.
- Provide a 48 by 48 PNG at minimum; common additional sizes include 16, 22, 24,
  32, 48, 64, 128, 256, and 512.
- Use one stable icon name without a filename extension in the desktop entry.
- Install the `.desktop` file under `share/applications` and icons under
  `share/icons/hicolor/<size>/apps`.
- Keep the fallback icon visually neutral enough to coexist with different
  desktop themes.
- Do not embed a machine-specific absolute path in the installed desktop entry.

Example:

```ini
[Desktop Entry]
Type=Application
Name=MyApp
Exec=MyApp
Icon=my-app
Categories=Utility;
```

```cmake
if(UNIX AND NOT APPLE AND NOT ANDROID)
    install(FILES resources/branding/generated/linux/my-app.desktop
        DESTINATION share/applications
    )
    install(FILES resources/branding/generated/linux/hicolor/48x48/apps/my-app.png
        DESTINATION share/icons/hicolor/48x48/apps
    )
    install(FILES resources/branding/generated/linux/hicolor/scalable/apps/my-app.svg
        DESTINATION share/icons/hicolor/scalable/apps
    )
endif()
```

Verify at least one GNOME-family and one KDE-family environment when both are
claimed. AppImage, Flatpak, Snap, Debian, and RPM packaging may require
additional metadata, but they must preserve the same stable icon identity.
Reconcile the desktop filename, package ID, exported icon names and actual
Wayland app ID or X11 window association where applicable. For Flatpak, follow
its application-ID-based export conventions; verify the exported desktop and
icon resources and the installed launcher. AppImage must verify its embedded
resources and desktop integration, not just the source hicolor directory.

## Web, WebAssembly And Installable PWA

Keep web branding at the web shell/deployment boundary, not inside the C++
domain or a Qt resource that the browser cannot fetch. Distinguish a browser
page, a WASM application and an installable PWA; do not claim installability
from an executable or manifest file alone.

- Supply browser favicon resources with appropriate HTML references and an
  Apple touch icon when supported targets require it.
- For installable web apps, provide a manifest with correct icon URLs, actual
  sizes, media types and purpose values. Common Chromium install targets use
  192 and 512 pixel PNGs; verify the selected browser's current requirements.
- Prefer distinct `any`, `maskable` and, where applicable, `monochrome` assets.
  A maskable icon needs full-bleed background and important content inside a
  centered circle of radius 40% of the shorter image side (not a square).
  A monochrome icon must remain legible through its alpha silhouette and user
  agent tint. Do not reuse Android's different adaptive safe-zone dimensions.
- Validate deployed relative URL resolution, HTTP responses, decoded images,
  MIME types, manifest linkage and browser-specific installability conditions.
- Inspect tabs, bookmarks, home screen, installed PWA launcher and actual
  platform masks on claimed browsers. Test a fresh install and icon updates;
  browser and service-worker caching may retain prior resources.

Example manifest fragment (sizes and paths are illustrative):

```json
{
  "icons": [
    {"src":"icons/app-192.png","sizes":"192x192","type":"image/png","purpose":"any"},
    {"src":"icons/app-512.png","sizes":"512x512","type":"image/png","purpose":"any"},
    {"src":"icons/maskable-512.png","sizes":"512x512","type":"image/png","purpose":"maskable"},
    {"src":"icons/mono-512.png","sizes":"512x512","type":"image/png","purpose":"monochrome"}
  ]
}
```

## In-Application Brand Mark

The logo rendered in a header, About page, onboarding screen, or empty state is
an interface asset, not a launcher artifact.

- Select the approved in-application mark explicitly. A product may intentionally
  use its Apple composition inside the app, but this is a product decision, not
  a cross-platform default.
- Keep `opacity: 1.0` unless disabled or transient state is intentional.
- Avoid scaling a 1024 pixel raster down to a 24- or 40-pixel header on every
  frame. Provide an SVG or size-appropriate lossless variants.
- For Qt Quick raster images, set a deliberate `sourceSize`, preserve aspect
  ratio, and verify whether `mipmap` improves or blurs the actual target size.
- Do not recolor a full-color brand icon through a generic disabled-state or
  toolbar-icon component.
- Keep the mark out of button-opacity inheritance and disabled parent opacity.
- Test on light and dark surfaces, at device pixel ratios 1 and 2 or higher, and
  at the smallest mobile header size.
- Provide an accessible name when the logo conveys identity or navigation.

Example QML boundary:

```qml
Image {
    id: appMark
    source: Qt.resolvedUrl("../assets/brand/app-mark-128.png")
    sourceSize.width: Math.round(width * Screen.devicePixelRatio)
    sourceSize.height: Math.round(height * Screen.devicePixelRatio)
    fillMode: Image.PreserveAspectFit
    asynchronous: false
    cache: true
    opacity: 1.0
}
```

The exact `sourceSize` and raster variant depend on the product. Rendered evidence
must decide whether the mark is crisp; copying this snippet is not proof.

## Deterministic Generation

A generator must:

- accept only approved source assets and explicit platform profiles;
- preserve aspect ratio and optical center;
- encode Android foreground scale and safe-zone policy as named constants;
- generate all required density and container variants deterministically;
- avoid upscaling above the master source resolution;
- preserve or remove alpha only where the target platform requires it;
- write generated files only under the generated platform boundary;
- fail when a required source, external encoder, size, or output is missing;
- print the exact generated files and dimensions;
- be idempotent.

Generated files may be committed when platform packaging requires ready assets or
when reproducible generation tools are unavailable in normal builds. The project
must choose and document one policy. Never hand-edit a generated icon and leave
the generator stale.

## Verification Contract

Static verification should check:

- source masters exist and meet minimum dimensions;
- source and generated files decode successfully;
- no unintended resize or aspect-ratio distortion occurred;
- every required ICO representation exists;
- `.icns`, Icon Composer, or Apple asset-catalog outputs are valid and
  target-referenced;
- Android adaptive XML references existing foreground, background, round, and
  monochrome resources;
- Android meaningful foreground bounds stay inside the declared safe-zone policy;
- iOS compatibility asset-catalog JSON references existing files and the expected
  icon set;
- Linux desktop-entry icon names match installed hicolor assets;
- CMake references project-relative existing paths;
- native package identifiers and filenames derive from the approved product
  identity.

Rendered verification must inspect the actual packaged product, not only source
PNGs. For macOS, launch the packaged `.app` through its normal entry point and
inspect the Dock icon after startup. Verify that it still uses the approved bundle
composition, not a generic runtime window icon or an in-app mark. A correct
Finder icon before launch does not satisfy this check.

| Platform | Required contexts |
|---|---|
| Android | launcher masks, App info, Settings, overview/recents, themed icon when supported |
| iOS/iPadOS | Home Screen, Settings, search, notifications, archive validation |
| macOS | Dock, Finder, Launchpad, Spotlight, app switcher, About |
| Windows | title bar, taskbar, Start, Search, Explorer, Alt+Tab, installed apps |
| Linux | application menu, dock/task manager, desktop entry, package/AppImage context |
| Web/PWA | browser tab, bookmark, installed launcher, touch icon, masks and tint where supported |
| In-app | mobile and desktop headers, About, light/dark, DPR 1 and high-DPI |

Record the exact device, OS, launcher or desktop environment, mask, appearance,
package type, and result. A generated file list is not visual evidence.
Record independent PASS/FAIL/NOT VERIFIED for static source checks, native
asset compilation, package/deployment inspection, installed rendered appearance
and store/channel validation. Record package revision/hash, exact OS/SDK/browser,
commands and screenshots or other actual evidence. Unavailable tools or channels
remain NOT VERIFIED; static output cannot substitute for a native appearance.
Do not demand a store upload for a channel outside approved scope.

## Cache And Reinstallation

Operating systems and launchers cache application icons. When a newly generated
icon does not appear:

1. verify the built package contains the new bytes and resource references;
2. compare checksums with the installed package when possible;
3. uninstall the previous mobile package before reinstalling;
4. clear only the relevant development launcher or packaging cache when needed;
5. do not keep changing artwork until the package and cache path are proven.

Cache behavior is a diagnostic concern, not permission to report an unverified
icon as fixed.

## Common Failure Patterns

### One Precomposed Bitmap Everywhere

**Incorrect**

```text
apple-rounded-icon.png
    → Android foreground
    → Windows ICO
    → Linux icon
    → in-app 24 px header
```

This confuses brand identity with platform composition and commonly causes
Android double masking, cramped safe zones, blurred headers, and poor small-size
Windows rendering.

**Correct**

```text
canonical mark
    → Apple composition → iOS/macOS icon workflow
    → platform composition → Android layers + Windows ICO + Linux hicolor
    → UI mark → size-appropriate in-app asset
```

### Android Mark Touches The Mask

**Incorrect response**: add another circular background around the foreground.

**Correct response**: inspect meaningful foreground bounds, reduce optical scale,
restore transparent inset inside the 108 dp layer, and preview multiple masks.

### Double-Rounded Apple Icon

**Incorrect response**: take an approved rounded Apple composition and apply a
second rounded-rectangle clipping mask during generation.

**Correct response**: identify whether the input is an unmasked layer source or
an already approved composition, then apply exactly the packaging transformation
required by the selected Apple workflow.

### Faded In-App Logo

Inspect parent opacity, disabled-state propagation, colorization, asynchronous
loading, filtering, `sourceSize`, and raster downscaling. Do not compensate by
increasing saturation or changing the master artwork before locating the render
cause.

## Final Acceptance Checklist

- [ ] Product name and icon sources are human-approved.
- [ ] Current official requirements and selected SDK/OS/browser/channel matrix
      are recorded; released and preview requirements are distinguished.
- [ ] Native appearance variants and older deployment fallbacks are verified
      where claimed, without flattening platform-controlled materials.
- [ ] Web/PWA manifest purposes, served resources and installed masks are
      independently verified where applicable.
- [ ] Canonical mark, Apple composition, non-Apple composition, and UI mark have
      explicit ownership.
- [ ] No platform receives another platform's pre-masked artifact by accident.
- [ ] Apple assets use the selected layered, asset-catalog, or bundle workflow
      without double masking.
- [ ] Android uses adaptive foreground/background layers, safe-zone-aware scale,
      and monochrome support where required.
- [ ] Windows has a verified multi-representation ICO and package assets when
      applicable.
- [ ] Linux installs a stable icon name into hicolor plus a matching desktop
      entry.
- [ ] In-app marks are crisp, full-opacity, and verified at actual header sizes.
- [ ] Generation is deterministic, idempotent, and not contradicted by hand edits.
- [ ] Static validation passes for every generated format and resource reference.
- [ ] Rendered verification covers every claimed platform and system context.
- [ ] Cache or stale-install effects were ruled out with package evidence.
- [ ] The final report marks unavailable SDKs, devices, stores, or package
      contexts `NOT VERIFIED`.
