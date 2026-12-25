[![release](https://img.shields.io/badge/v0.0.1-a6e3a1?style=for-the-badge&labelColor=1e1e2e&logoColor=a6e3a1&label=release)](https://github.com/AndyLocks/tasse/releases/tag/v0.0.1)
[![gpl](https://img.shields.io/badge/gpl-f9e2af?style=for-the-badge&label=license&labelColor=1e1e2e)](https://github.com/AndyLocks/tasse/blob/master/LICENSES/GPL-3.0-or-later.txt)
[![gpl](https://img.shields.io/badge/AUR-89b4fa?style=for-the-badge&labelColor=1e1e2e&logo=archlinux&logoColor=cdd6f4)](https://aur.archlinux.org/packages/tasse)

Allows applying templates, replacing desired content with desired values.

# Quick start

Create a template with the following structure:

```
template
├── .tasseignore
├── file
├── file2
└── file3.tasse

   │ File: .tasseignore
───┼────────────────────────────
 1 │ file2

   │ File: file
───┼────────────────────────────
 1 │ Hello World!!!

   │ File: file2
───┼────────────────────────────
 1 │ This file will be ignored.

   │ File: file3.tasse
───┼────────────────────────────
 1 │ Current user: {[USER]}
```

Fast creation:

```sh
base64 -d <<< "H4sIAAAAAAAAA+3Wy0rEMBgF4DzK3xcYk+ZScCuCay+4EBeViVqIU0lTXIjvbuowU0fUbpoU8Xyb\
LBrIXw4nbbBPz64O9oilw6NK62EVleaf1x0mtBRSKim5YFwIIyUjnXCmvb4LtSdijXNN/cu+qed/\
VNjlf984K1eh7jo79xlDwEapn/MvzZf8pakUIz73IN/55/mf9N7bTaC+s/6YXm+uLk7Pb9+Wngpy\
Oeh/ojMm+y/G/gtlYv9LHa8B9D+DM+tcS9etd+uiKJaeBnI76H+Z5ozJ/sty7H9VffTfaPQ/h8vH\
pqMhe3qJb0h3lpqHTevterX0ZJDDvv/bX/9t+DOfMdl/rsf+m7hPKGHw/c8i4bUPAAAAAAAAAAAA\
AAALeQcu7nd/ACgAAA==" | tar -xz
```

This uses the template, creating a new directory `target` with changes provided if required by the template, using environment variables:

```sh
tasse template . target
```

- `file2` is ignored, since it is listed in the `.tasseignore` file.
- `file3.tasse` is a template file containing the `{[USER]}` syntax, which is replaced with a value taken from the `tasse` environment. This can be changed: `USER=new tasse template . target`
- `file` is copied as is, without changes.

# CLI

```
tasse [FLAGS] <TEMPLATE> <TARGET>
tasse [FLAGS] <TEMPLATE> <TARGET> <NAME>
```

- `<TEMPLATE>`: path to the template.
- `<TARGET>`: the directory where the result of applying the template is placed.
- `<NAME>`: the name of the result (by default, it is the name of the template `<TEMPLATE>`).

## Flags

- `-c` `--use-default`: use the `~/.tasse` directory instead of the current (`$PWD`) directory for template searching.
- `-l` `--list`: list all variables in the `<TEMPLATE>`.
- `-i` `--input`: use `$EDITOR` (vi by default, if no `$EDITOR` is provided in the environment) for editing variables in the template while applying it.

## Files with `.tasse` extension

Files with the `.tasse` extension appear in the result directory without this extension. The `{[VAR]}` syntax is replaced with values from the `tasse` environment. Using the `-i` flag allows you to edit these variables interactively with the editor specified in the `$EDITOR` variable.

# Build

```sh
just build release
```

or

```sh
cmake -B build -S .
cmake --preset release
cmake --build --preset release
```

Bin: `build/release/tasse`
