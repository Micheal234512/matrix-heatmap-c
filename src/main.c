#include <stdio.h>

#define ROWS 4
#define COLS 4

#define ESC "\033"

int main (void) {

    // clang-format off
    float matrix[ROWS * COLS] = {
        1,2,3,4,
        1,2,3,4,
        1,2,3,4,
        1,2,3,4,
    };
    // clang-format on

   // ESC[38;2;⟨r⟩;⟨g⟩;⟨b⟩m Select RGB foreground color
   // ESC[48;2;⟨r⟩;⟨g⟩;⟨b⟩m Select RGB background color


   // Get the range 
   float min = matrix[0], max =matrix[0];
   for (size_t i = 0; i < ROWS * COLS; ++i) {
    float val = matrix[i];
    if (val < min) {min=val;}
    if (val > max) {max=val;}

   }
    
    for (size_t i =0; i < ROWS / 2; ++i) {
        for (size_t j = 0; j < COLS; ++j) {
            size_t mat_row_fg = i * 2 + 0;
            size_t mat_row_bg = i * 2 + 1;

            printf(" [%zu,%zu]\n", mat_row_fg, mat_row_bg);

            float val_fg = matrix[mat_row_fg * COLS + j];
            float val_bg = matrix[mat_row_bg * COLS + j];


            //int lum_fg = (val_fg - min) / (max - min)

            //char *fg =  ESC "[38;2;⟨r⟩;⟨g⟩;⟨b⟩m";
           // printf("\u2580");
        }
        printf("\n");
    }

    return 0;
}