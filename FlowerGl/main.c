#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "raylib.h"

#define W 200
#define H 110
#define CW 5
#define CH 7

float ss(float a, float b, float x) {
    float k = (x - a) / (b - a);
    if (k < 0) k = 0;
    if (k > 1) k = 1;
    return k * k * (3 - 2 * k);
}

float rnd(float a, float b, float c) {
    float s = sinf(a * 12.9898f + b * 78.233f + c * 37.719f) * 43758.5453f;
    return s - floorf(s);
}

int main() {
    char screen[H][W];
    float t = 0.0f;
    float zbuf[H][W];
    char shade[] = ".:-=+*#%@";
    Color colors[] = {
        {40, 0, 10, 255}, {65, 0, 20, 255}, {90, 0, 30, 255},
        {115, 5, 40, 255}, {140, 10, 50, 255}, {165, 20, 60, 255},
        {190, 40, 80, 255}, {210, 70, 105, 255}, {230, 110, 140, 255},
        {110, 60, 0, 255}, {140, 80, 0, 255}, {170, 100, 0, 255},
        {200, 120, 0, 255}, {225, 145, 10, 255}, {245, 170, 30, 255},
        {255, 195, 60, 255}, {255, 215, 100, 255}, {255, 235, 150, 255}
    };
    int lvl[H][W];
    float open = 1.57f;
    float size = 0;
    float tilt = -2.5f;
    float T = 0;

    float ct = cosf(tilt), st = sinf(tilt);

    InitWindow(W * CW, H * CH, "bloom");
    SetTargetFPS(20);

    while (!WindowShouldClose()) {
        memset(screen, ' ', sizeof screen);

        T += GetFrameTime();
        if (T >= 20) T -= 20;

        size = ss(0, 2, T);
        open = 1.57f - ss(2, 6, T) * (1.57f - 0.5f);
        t = T / 20 * 6.28;

        // z-buffer
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                zbuf[i][j] = 1e9f;
                lvl[i][j] = -1;
            }
        }

        for (int layer = 0; layer < 3; layer++) {
            float lsize = 1.0 - layer * 0.3f;
            float lturn = layer % 2 * 0.628;
            float lopen = open + layer * 0.4;
            if (lopen > 1.57f) lopen = 1.57f;
            float co = cosf(lopen), so = sinf(lopen);
            for (float spin = 0; spin < 6.28f; spin += 1.256f) {
                float cs = cosf(spin + lturn + t), sn = sinf(spin + lturn + t);
                for (float rr = 0.0f; rr <= 3.0f; rr += 0.05f) {
                    for (float a = 0; a < 6.28f; a += 0.03f) {
                        float px = cos(a) * rr + 3;

                        float u = px / 6;

                        float r2 = 0, r3 = 0, tau = 0;
                        if (T > 14) {
                            float r1 = rnd(a, rr, spin + layer);
                            r2 = rnd(rr, spin, a + layer);
                            r3 = rnd(spin, a, rr + layer);

                            float delay = 14 + layer * 0.4f + r1 * 0.5f;
                            tau = T - delay;
                            if (tau < 0) tau = 0;
                            if (tau > 0 && r1 > 0.2f) continue;
                        }

                        float py = sin(a) * rr * 0.4f;
                        float pz = 0.5f * py * py - 1.5f * u * u;

                        float nx = 0.5 * u;
                        float ny = -py;
                        float nz = 1;

                        float nx1 = nx * co - nz * so;
                        float nz1 = nx * so + nz * co;

                        float nx2 = nx1 * cs - ny * sn;
                        float ny2 = nx1 * sn + ny * cs;

                        float ny3 = ny2 * ct - nz1 * st;
                        float nz3 = ny2 * st + nz1 * ct;

                        px *= size * lsize;
                        py *= size * lsize;
                        pz *= size * lsize;

                        float x0 = px * co - pz * so;
                        float z0 = px * so + pz * co;

                        float x1 = x0 * cs - py * sn;
                        float y1 = x0 * sn + py * cs;

                        float x2 = x1;
                        float y2 = y1;
                        float z2 = z0;

                        float y3 = y2 * ct - z2 * st;
                        float z3 = y2 * st + z2 * ct;

                        x2 += tau * tau * 3 + (r2 - 0.5) * tau * 4;
                        y3 += tau * tau * 1 + (r3 - 0.5) * tau * 4;

                        float dist = z3 + 20;
                        float scale = 130 / dist;

                        int col = (int) roundf(W / 2 + x2 * (float) CH / CW * scale);
                        int row = (int) roundf(H / 2 - y3 * scale);

                        if (row >= 0 && row < H && col >= 0 && col < W) {
                            if (z3 < zbuf[row][col]) {
                                zbuf[row][col] = z3;
                                // float b = (7 - z3) / 14;
                                // b = b * 0.5f + u * 0.5f;
                                // float b= -nz3;
                                float len = sqrtf(nx2 * nx2 + ny3 * ny3 + nz3 * nz3);
                                nx2 /= len;
                                ny3 /= len;
                                nz3 /= len;

                                if (nz3 > 0) {
                                    nx2 = -nx2;
                                    ny3 = -ny3;
                                    nz3 = -nz3;
                                }

                                float d = nx2 * -0.4f + ny3 * 0.6f + nz3 * -0.7f;
                                if (d < 0) d = 0;

                                float b = 0.4f + 0.6f * d - layer * 0.15f;

                                int ind = b * 8;
                                if (ind < 0) ind = 0;
                                if (ind > 8) ind = 8;
                                screen[row][col] = shade[ind];
                                lvl[row][col] = ind;
                            }
                        }
                    }
                }
            }
        }
        for (int k = 0; k < 300; k++) {
            float r = sqrtf((k + 0.5f) / 300) * 0.9f;
            float ang = k * 2.39996f + t;
            float csize = ss(3, 5, T) - ss(16, 17, T);
            if (csize == 0) break;

            float x2 = r * cosf(ang) * csize;
            float y2 = r * sinf(ang) * csize;
            float z2 = 0.3f * (1 - r * r + 3) * csize;

            float y3 = y2 * ct - z2 * st;
            float z3 = y2 * st + z2 * ct;

            float dist = z3 + 20;
            float scale = 130 / dist;

            int col = (int) roundf(W / 2 + x2 * (float) CH / CW * scale);
            int row = (int) roundf(H / 2 - y3 * scale);

            if (row >= 0 && row < H && col >= 0 && col < W) {
                if (z3 < zbuf[row][col]) {
                    zbuf[row][col] = z3;
                    int ind = (1 - r / 0.9f) * 8;
                    if (ind < 0) ind = 0;
                    if (ind > 8) ind = 8;
                    screen[row][col] = shade[ind];
                    lvl[row][col] = 9 + ind;
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                if (lvl[i][j] != -1) {
                    char s[2] = {screen[i][j], '\0'};
                    DrawText(s, j * CW, i * CH, 8, colors[lvl[i][j]]);
                }
            }
        }
        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
