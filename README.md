# Bachav

**Bachav** is a command-line shell written in C

## About

Bachav is mostly a personal project, so don't expect constant or regular updates.
This project is still under very early development, so bugs are to be expected.

## License

Bachav is proprietary software. All rights to its source code and associated materials are reserved by the author.

Viewing the source code does not grant permission to copy,
modify, redistribute, or reuse it without explicit permission.

### Collaboration/public usage

If you want to collaborate or use Bachav publicly in any of your projects (ex., implementing it as the default shell in an OS),
you must directly ask me beforehand. 

You can contact me on any of my social media:

- Twitter: @wheresnasho
- Discord: wernasho
- Reddit: u/wernasho

Don't be shy to ask! Collaboration and usage are welcome, I just want to be notified first.

## Features

- Custom command system
- (Some) basic file management commands.
- Directory navigation and inspection.
- Simple command syntax.

## Available Commands

| Command | Description |
|---|---|
| `nf` | Creates files |
| `nd` | Creates directories |
| `curr` | Displays current directory |
| `peek` | Lists directory contents |
| `ncd` | Creates a new directory and changes into it |
| `quit` | Exits Bachav. |
| `cd` | Changes current working directory |
| `del` | Deletes files and directories |

*Command availability and functionality may change during development.*

## Usage

Bachav uses the following command prompt:

```text
bcv@directory -> 
```

Commands are entered directly after the prompt.

## Compilation 

Clone this repository and compile its source files to get the executable:

```bash
gcc *.c -o bachav
```

## Version 

**Current version**: `v1.3.0` | `4_2026.12_r3-indev.feat`

## Known bugs

There are no bugs in this version that I am aware of (hooray!)

## Upcoming features

- `move` command 
- `copy` command
- scripts
- named parameters
