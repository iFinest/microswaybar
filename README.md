# microswaybar

A minimal swaybar/i3bar status_command (using the JSON swaybar-protocol) written in C

Currently outputs CPU usage, Load averages, Load 1m/5m and 5m/15m ratios, AMD GPU usage, memory and of course date/time.
After finishing all the stat displays, I'll focus on making it a bit more customizable with a config file.


## Installation

### Building

Make sure you have CMake >= 4.5 and preferably the latest compiler versions (GCC >= 16 or Clang >= 23), since microswaybar uses the C23 standard.

Initialize CMake project:

``` bash
cmake -S . -B build
```

> Note: If you want to use another compiler like Clang, add `CC=<compiler name>` before `cmake`.

Build:

``` bash
cmake --build build
```

> Note: You can append `-j <number of logical cores>` to compile faster.

### Installing to sway/i3-bar

Test that the compiled binary runs without errors by running:

``` bash
build/microswaybar
```

If it starts outputting a JSON stream, you can use it in your sway/i3-bar.

To do so, either move the binary (`.../build/microswaybar`) to a directory recognized by `$PATH`.
> Note: You can also or add the binary itself to `$PATH`, although it's not recommended. You can also move the `.../build/microswaybar` binary to a directory and call it from there with an absolute path like `~/some/directory/microswaybar`.

After adding to `$PATH`, add the following line in your sway/i3-bar config:

``` conf
bar {
    status_command microswaybar
}
```

Reload your sway/i3 config (the default keybind is `$mod+Shift+c`).

