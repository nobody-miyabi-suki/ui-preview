# MAI UI preview

Renders the MAI Core TFT screens on your PC, using your real firmware drawing code.
No ESP32 needed.

## UI Preview

![MAI Core V2.6 UI Preview](assets/2.6.png)

## How it works
- `stubs/` fake Arduino/Adafruit headers. The fake display prints each draw call
  (`frrect`, `fcirc`, `text`, ...) instead of drawing.
- `harness.cpp` #includes your `audio.cpp`, `display.cpp` and `rotary_menu.cpp`,
  sets up sample data, and calls each screen's draw function.
- `render.py` replays the logged calls onto a 128x160 image (4x scale) with Pillow.

## Run
    pip install pillow
    ./run.sh /path/to/Mai-Core-V2.5 preview.png

On Windows use WSL or Git Bash (needs g++).

## Edit it
- To preview a different state, edit the scenarios in `main()` in `harness.cpp`.
- The harness reaches into private members and file-level statics (`curPath`,
  `playing`, `volumePercent`, `clockFrameDrawn`, ...). If you rename those in the
  firmware, update the harness to match.
- It uses a stand-in font (not the real Adafruit 5x7 pixel font), so text looks
  a little different on the real TFT. Layout, positions and colors are exact.
- Animations show as a single frame.
