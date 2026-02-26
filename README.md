# box2d-debugdraw-raylib

This repository implements Box2d's debug-draw interface with Raylib.

It can be used to a number of prototyping purposes
or as a reference for creating a *proper* drawer.

![image](image.png)

The debug-draw takes an offset,
which marks the bottom-left corner of our *window* into the Box2d world.
This is then rendered to a RenderTexture2D, *facing the correct way*.
While one would normally flip a RenderTexture2D,
this one to be copied to the screen verbatim.
The size of our *world window* is determined by a scale parameter.

> [!NOTE]
> Since the purpose of this project requires simplicity, there is no optimization!
> What this means that a Thinkpad p50 will stutter at ~500 objects.

| File                     | Description |
| :----------------------- | :---------- |
| box2d-debugdraw-raylib.h | Main star, implements b2DebugDraw and has some helpers. |
| box2d-easy.h             | Wrapper constructors for some simple shapes. |
| main.c                   | Creates objects, starts Raylib and runs the main loop. |
