# VHS Type Foundry 150

The central font catalogue lives in Ivan-VHS/DAK. Once [DAK PR #563](https://github.com/Ivan-VHS/DAK/pull/563) is merged and its build workflow publishes the ZIP, install with:

```bash
python scripts/install_vhs_type_foundry.py --destination assets/type-foundry
```

The installer uses Python's standard library and validates the 150-family catalogue plus the exact 150 TTF / 150 WOFF2 file counts. The app should bundle selected files locally; no runtime CDN is required.

Web: load local `fonts.css`, then use `.vhs-font-001` … `.vhs-font-150`. Qt: register selected files with `QFontDatabase::addApplicationFont`. Win32: register privately with `AddFontResourceExW`. Load only faces actually used by a screen.

Use display styles for branding, splash screens, title treatments and short labels. Retain a proven UI font for paragraphs, forms and dense navigation. Test Cyrillic fallback, clipping and display scaling. Keep `OFL.txt` with redistributed font software; kerning, hinting and linguistic proofing remain app QA.
