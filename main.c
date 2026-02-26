// @BAKE gcc -o $*.out $@ -lm -lbox2d -lraylib -std=c23 -ggdb
#include <math.h>
#include <raylib.h>
#include <box2d/box2d.h>
#include "box2d-debugdraw-raylib.h"
#include "box2d-easy.h"

const int W = 1000;
const int H = 1000;

b2WorldId world;

void init_world(void) {
    box2d_easy_init();

    /* --- Create world --- */
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = (b2Vec2){0.0f, -9.8f};
    world = b2CreateWorld(&worldDef);

    box2d_easy_capsule(
        world,
        (b2Vec2) {
            10,
            -50,
        },
        (b2Capsule) {
            .center1 = (b2Vec2) {
                -10,
                -50,
            },
            .center2 = (b2Vec2) {
                0,
                50,
            },
            10
        }
    );

    box2d_easy_rect(
        world,
        (Rectangle) {
            .x      = -200,
            .y      = -400,
            .width  = 400,
            .height = 30,
        }
    );

    box2d_easy_rect(
        world,
        (Rectangle) {
            .x      = -200,
            .y      = -500,
            .width  = 30,
            .height = 500,
        }
    );

    box2d_easy_rect(
        world,
        (Rectangle) {
            .x      = 200,
            .y      = -500,
            .width  = 30,
            .height = 500,
        }
    );

    box2d_easy_tri(
        world,
        (b2Vec2) {
            0,
           -300,
        },
        60
    );

    do {
        for (int i = 0; i < 100; i++) {
        box2d_easy_ball(
            world,
            (b2Vec2) {
                60,
                100,
            },
            20
        );
        }
    } while (0);

    do {
        box2d_easy_ball(
            world,
            (b2Vec2) {
                100,
               -100,
            },
            30
        );
        box2d_easy_ball(
            world,
            (b2Vec2) {
                100 + 30,
               -100,
            },
            30
        );
    } while (0);

    do {
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100,
               -100,
            },
            30
        );
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100 + 30,
               -100,
            },
            30
        );
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100 + 30 + 30,
               -100,
            },
            30
        );
    } while (0);

    do {
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100,
                100,
            },
            30
        );
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100 + 30,
                100,
            },
            30
        );
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100,
                100 - 30,
            },
            30
        );
        box2d_easy_ball(
            world,
            (b2Vec2) {
               -100 + 30,
                100 - 30,
            },
            30
        );
    } while (0);
}

int main(void) {
    InitWindow(W, H, "Raylib - Hello World");
    SetTargetFPS(60);

    init_world();

    draw_context_t my_context = (draw_context_t) {
        .world_offset = (Vector2) {
           -300,
           -450,
        },
        .scale = 1.3f,
    };
    RenderTexture2D screen_pip = LoadRenderTexture(900, 900);

    b2DebugDraw dd = Createb2RaylibDebugDraw(&my_context, true);

    while (!WindowShouldClose()) {
        b2World_Step(world, 0.2, 1);

        for (
          int i = (BeginTextureMode(screen_pip), 0);
          i == 0;
          EndTextureMode(), i++
        ) {
            ClearBackground(RAYWHITE);
            b2World_Draw(world, &dd);
        }

        for (
          int i = (BeginDrawing(), 0);
          i == 0;
          EndDrawing(), i++
        ) {
            ClearBackground(SKYBLUE);
            DrawTextureRec(
                screen_pip.texture,
                (Rectangle) {
                    0,
                    0,
                    screen_pip.texture.width,
                    screen_pip.texture.height,
                },
                (Vector2) {
                    30,
                    30,
                },
                WHITE
            );
        }

    }

    return 0;
}
