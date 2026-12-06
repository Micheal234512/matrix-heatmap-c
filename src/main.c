
#include <stdio.h>
#include <math.h>

#define ROWS 35
#define COLS 64

#define ESC "\033"
#define RES ESC "[0m"



int main (void) {

    // clang-format off
    float matrix[ROWS * COLS] = {0};

   // ESC[38;2;⟨r⟩;⟨g⟩;⟨b⟩m Select RGB foreground color
   // ESC[48;2;⟨r⟩;⟨g⟩;⟨b⟩m Select RGB background color

   // Set the matrix values
   for (size_t i = 0; i < ROWS; ++i) {
    for (size_t j = 0; j < COLS; ++j) {
        float x = (float)j / COLS - 0.5f;
        float y = (float)i / ROWS - 0.5f;

        matrix[i * COLS + j] = cosf(x * 10) * x + sinf(y * 3);
    }
   }


   // Get the range 
   float min = matrix[0], max =matrix[0];
   for (size_t i = 0; i < ROWS * COLS; ++i) {
    float val = matrix[i];
    if (val < min) {min=val;}
    if (val > max) {max=val;}

   }

    float range = max - min;

    // Grayscale
    for (size_t i =0; i < (ROWS + 1) / 2; ++i) {
        for (size_t j = 0; j < COLS; ++j) {
            size_t mat_row_fg = i * 2 + 0;
            size_t mat_row_bg = i * 2 + 1;

            // Foreground (top half)
            float val_fg = matrix[mat_row_fg * COLS + j];
            int lum_fg = (int) ((val_fg - min) / range * 255);
            printf(ESC "[38;2;%d;%d;%dm", lum_fg, lum_fg, lum_fg);

            // Background (buttom half)
            if (mat_row_bg < ROWS) {
                float val_bg = matrix[mat_row_bg * COLS + j];
                int lum_bg = (int) ((val_bg - min) / range * 255);
                printf(ESC "[48;2;%d;%d;%dm", lum_bg, lum_bg, lum_bg);
            }

            printf("\u2580");
        }
        printf(RES "\n");
    }

    // Colors
    float max_abs = fabsf(min) > fabsf(max) ? fabsf(min) : fabsf(max);

    for (size_t i =0; i < (ROWS + 1) / 2; ++i) {
        for (size_t j = 0; j < COLS; ++j) {
            size_t mat_row_fg = i * 2 + 0;
            size_t mat_row_bg = i * 2 + 1;

            int r = 0, g = 0, b = 0;

            // Foreground (top half)
            float val_fg = matrix[mat_row_fg * COLS + j] / max_abs;
            r = (int)((0.5f - val_fg * 0.5f) * 255);
            b = (int)((val_fg * 0.5f + 0.5f) * 255);
            printf(ESC "[38;2;%d;%d;%dm", r, g, b);

            // Background (buttom half)
            if (mat_row_bg < ROWS) {
                float val_bg = matrix[mat_row_bg * COLS + j] / max_abs;
                r = (int)((0.5f - val_bg * 0.5f) * 255);
                b = (int)((val_bg * 0.5f + 0.5f) * 255);
                printf(ESC "[48;2;%d;%d;%dm", r, g, b);
            }

            printf("\u2580");
        }
        printf(RES "\n");
    }

    


    return 0;
}