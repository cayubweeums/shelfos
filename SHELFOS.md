# SHELFos

Thin, attributed fork of [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader) for first-party [Shelf](https://github.com/rjyates/Shelf) sync and download.

CrossPoint source remains MIT-licensed upstream work; keep their copyright notices. Combined firmware binaries are GPLv3 because of wolfSSL — ship notices/source with every `.bin` release (see `licenses/`).

## Delta (keep this list short)

| Change | Why |
| --- | --- |
| `src/network/OtaUpdater.cpp` → `cayubweeums/shelfos` Releases | Device updates must never pull stock CrossPoint |
| **Settings → Connectivity → Shelf** | One screen: Shelf URL + OPDS Basic user/pass → writes OPDS server named `Shelf` (`…/api/v1/opds`) + KOSync store (server type KoSync) |
| **File Transfer → Shelf** | First-party catalog entry → `OpdsBookBrowserActivity` locked to the `Shelf` OPDS server (same CrossPoint font/UI theme). Unconfigured → Settings → Shelf | 
| `src/util/ShelfConfig.*` | Pure URL normalize / OPDS path helpers |
| English strings `STR_SHELF*` | Labels for Shelf settings + File Transfer row |

Release asset names still follow CrossPoint’s `crosspoint-<tag>-<board>.bin` pattern so OTA parsing stays upstream-compatible. Prefer publishing those names (X4 uses the combined `x3-x4` asset).

## Branches

| Branch | Role |
| --- | --- |
| `develop` | Default. Upstream sync + feature integration. |
| `main` | SHELFos **release train** only. Auto-release (when wired) runs from here. |

**GitHub ruleset** `SHELFos main release gate` (active): `main` accepts **PRs only** (squash/rebase), no force-push, no deletion, **no admin bypass**. Upstream sync PRs must target **`develop`**, never `main`. Promote to `main` with an intentional PR when you want a SHELFos OTA release.

Rules live in GitHub Settings → Rules (not as a file you can merge around). Public free repos support repository rulesets.

## Upstream sync

Fetch `crosspoint-reader/crosspoint-reader` `develop` and open a PR into **this fork’s `develop`**. Resolve conflicts only in the files above. Do not open upstream-sync PRs against `main`.
