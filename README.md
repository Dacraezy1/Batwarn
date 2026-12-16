# batwarn

A small C daemon that watches your battery and runs the commands you define in `config.h` when it drops below set percentages while discharging

## Requirements

- C11 compiler and POSIX libc
- A notification daemon like mako or dunst if using `notify-send`

## Installation

Edit `config.def.h` (or `config.h`) to set your battery and commands, then:

```sh
make
sudo make install
```

## Usage

Start `batwarn` from your window manager or compositor config:

```sh
# for sway
exec batwarn

# for xinitrc
batwarn &
```

