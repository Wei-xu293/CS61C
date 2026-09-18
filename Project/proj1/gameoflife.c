/************************************************************************
**
** NAME:        gameoflife.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Justin Yokota - Starter Code
**				Wei Xu
**
**
** DATE:        2020-08-23
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "imageloader.h"

const int dx[8] = {-1,-1,-1,0,1,1,1,0};
const int dy[8] = {-1,0,1,1,1,0,-1,-1};

uint8_t change_state(uint8_t p, int next_state, int bit) {
    if (next_state) {
        p |= (uint8_t)(1U << bit);
    } else {
        p &= (uint8_t)~(1U << bit);
    }
    return p;
}

//Determines what color the cell at the given row/col should be. This function allocates space for a new Color.
//Note that you will need to read the eight neighbors of the cell in question. The grid "wraps", so we treat the top row as adjacent to the bottom row
//and the left column as adjacent to the right column.
Color *evaluateOneCell(Image *image, int row, int col, uint32_t rule)
{
	Color *c = (Color *)malloc(sizeof(Color));
	uint8_t r = image->image[row][col].R;
	uint8_t g = image->image[row][col].G;
	uint8_t b = image->image[row][col].B;
	uint32_t rows = image->rows, cols = image->cols;
	uint8_t neighborsRed[8], neighborsGreen[8], neighborsBlue[8];
	for (int i = 0; i < 8; ++i) {
		int nr = (row + dx[i] + rows) % rows;
		int nc = (col + dy[i] + cols) % cols;
		neighborsRed[i] = image->image[nr][nc].R;
		neighborsGreen[i] = image->image[nr][nc].G;
		neighborsBlue[i] = image->image[nr][nc].B;
	}
	for (int i = 0; i < 24; ++i) {
		int live = 0;
		int curr_state = 0;
		int bit_idx = i % 8;
		if (i < 8) {
			curr_state = (r >> bit_idx) & 1;
			for (int j = 0; j < 8; ++j) {
				live += (neighborsRed[j] >> bit_idx) & 1;
			}
		} else if (i < 16) {
			curr_state = (g >> bit_idx) & 1;
			for (int j = 0; j < 8; ++j) {
				live += (neighborsGreen[j] >> bit_idx) & 1;
			}
		} else {
			curr_state = (b >> bit_idx) & 1;
			for (int j = 0; j < 8; ++j) {
				live += (neighborsBlue[j] >> bit_idx) & 1;
			}
		}
		int check_bit = curr_state ? (live + 9 ): live;
		int next_state = (rule >> check_bit) & 1;
		if (i < 8) {
			r = change_state(r, next_state, bit_idx);
		} else if (i < 16) {
			g = change_state(g, next_state, bit_idx);
		} else {
			b = change_state(b, next_state, bit_idx);
		}
	}
	c->R = r, c->G = g, c->B = b;
	return c;
}

//The main body of Life; given an image and a rule, computes one iteration of the Game of Life.
//You should be able to copy most of this from steganography.c
Image *life(Image *image, uint32_t rule)
{
	if (!image) return NULL;
	Image *new_img = (Image *)malloc(sizeof(Image));
	if (!new_img) return NULL;
	new_img->rows = image->rows;
	new_img->cols = image->cols;
	
	new_img->image = (Color **)malloc(image->rows * sizeof(Color *));
	if (!new_img->image) {
        free(new_img);
        return NULL;
    }

	for (uint32_t i = 0; i < image->rows; i++) {
		new_img->image[i] = (Color *)malloc(image->cols * sizeof(Color));
		for (uint32_t j = 0; j < image->cols; j++) {
			Color *c = evaluateOneCell(image, i, j, rule);
			if (c) {
				new_img->image[i][j] = *c; // Copy data
				free(c);                   // Free heap allocation
			}
		}
	}
	return new_img;
}

/*
Loads a .ppm from a file, computes the next iteration of the game of life, then prints to stdout the new image.

argc stores the number of arguments.
argv stores a list of arguments. Here is the expected input:
argv[0] will store the name of the program (this happens automatically).
argv[1] should contain a filename, containing a .ppm.
argv[2] should contain a hexadecimal number (such as 0x1808). Note that this will be a string.
You may find the function strtol useful for this conversion.
If the input is not correct, a malloc fails, or any other error occurs, you should exit with code -1.
Otherwise, you should return from main with code 0.
Make sure to free all memory before returning!

You may find it useful to copy the code from steganography.c, to start.
*/
int main(int argc, char **argv)
{
	if (argc < 3) {
		return -1;
	}
	Image *img = readData(argv[1]);
	if (!img) return -1; 
	uint32_t rule =  (uint32_t)strtoul(argv[2], NULL, 16);
	Image *next_iter = life(img, rule);
	if (!next_iter) {
		freeImage(img);
		return -1;
	}
	writeData(next_iter);
	freeImage(next_iter);
	freeImage(img);
	return 0;
}
