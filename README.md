# Raytracing 2D

A simple 2D raytracing simulation built with [raylib](https://www.raylib.com/). A light source emits rays that reflect off a moving circle, visualized in real-time.

## Building

Requires raylib and its dependencies (GL, X11, pthread, etc.).

```bash
./build.sh
```

## Usage

```bash
./main
```

- Drag the small white circle with the mouse to move the light source.
- The large circle bounces around the screen and blocks/interacts with the rays.
