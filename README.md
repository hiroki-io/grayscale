# grayscale

A command-line tool to turn the macOS grayscale color filter on and off.

It does the same thing as System Settings > Accessibility > Display > Color
Filters with the Grayscale filter, but from the shell, so you can bind it to a
hotkey or run it from scripts.

## Build

```sh
make
sudo make install
```

## Usage

```sh
grayscale          # toggle
grayscale toggle
grayscale on
grayscale off
grayscale status   # prints "on" or "off"
```

## How it works

It reads the color filter state with `MADisplayFilterPrefGetCategoryEnabled` and
`MADisplayFilterPrefGetType`, and changes it with `MADisplayFilterPrefSetType`
and `MADisplayFilterPrefSetCategoryEnabled` from the MediaAccessibility
framework. It then calls `_UniversalAccessDStart` from the private
UniversalAccess framework so that the change takes effect immediately.

Grayscale counts as on only when color filters are enabled and the filter type
is Grayscale. If another color filter is active, `status` prints `off` and `off`
does nothing. `on` replaces the filter type selected in System Settings with
Grayscale, and `off` does not restore it.
