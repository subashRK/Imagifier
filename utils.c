#include<stdio.h>
#include<stdlib.h>

static int diff;

static void cut_part_x(unsigned char *img, int size, long long int total_size) {
	int start_crop = diff / 2, end_crop = (((float) diff / 2) + 0.5);
	unsigned char *ptr = img + start_crop * 3;

	while (total_size) {
		for (int j = 0; j < size; j++) {
			for (int i = 0; i < 3 /* 3 times as pixels = (uc8, uc8, uc8) */; i++) {
				*img++ = *ptr++;
			}
		}

		total_size -= (size + start_crop + end_crop);
		ptr += (start_crop + end_crop) * 3;
	}
}


static void cut_part_y(unsigned char *img, int y, int x) {
	unsigned char *ptr = img + (diff / 2 * x * 3);

	for (long long int i = 0; i < (long long int) y * x * 3; i++) {
		*img = *ptr;
		img++; ptr++;
	}
}

void truncate_img(unsigned char *i_img, unsigned char *t_img, int *ix, int *iy, int *tx, int *ty) {
	printf("Truncating Image!\n");

	if (*ix < *tx) {
		// Truncate target image
		diff = *tx - *ix;
		cut_part_x(t_img, *ix, (long long int) *tx * *ty);
		*tx = *ix;
	} else if (*ix > *tx) {
		diff = *ix - *tx;
		cut_part_x(i_img, *tx,  (long long int) *ix * *iy);
		*ix = *tx;
	}

	if (*iy < *ty) {
		// Truncate target image
		diff = *ty - *iy;
		cut_part_y(t_img, *iy, *tx);
		*ty = *iy;
	} else if (*iy > *ty) {
		diff = *iy - *ty;
		cut_part_y(i_img, *ty, *tx);
		*iy = *ty;
	}

	printf("Finished Truncating!\n");
}
