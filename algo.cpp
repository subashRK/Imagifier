#include"queue.h"
#include<stdlib.h>
#include<stdio.h>

#define HASH_GRAYSCALE(pixel) (((unsigned int) pixel[0] + pixel[1] + pixel[2]) / 3)
#define GET_Y(i, x) i / x
#define GET_X(i, x) i % x

#define LOG 1 // This value is set to 0 for a more faster execution avoiding thousands of system calls for printing!

Queue hash_map[256];

int first_fit(unsigned char *inp_img, unsigned char *tar_img, unsigned char **out_img, int x, int y) {
	long int tot_size = (long int) x * y, oi, ox, oy;

	#if LOG
	int count = 0;
	#endif

	unsigned char (*o_img)[x][3] = (unsigned char (*)[x][3]) malloc(tot_size * 3);  // * 3 for R,G,B
	unsigned char (*i_img)[x][3] = (unsigned char (*)[x][3]) inp_img;
	unsigned char (*t_img)[x][3] = (unsigned char (*)[x][3]) tar_img;
	unsigned char hash_i;

	*out_img = NULL;

	if (!o_img) return 1;

	for (int i = 0; i < y; i++)
		for (int j = 0; j < x; j++) {
			hash_i = HASH_GRAYSCALE(t_img[i][j]);
			if (hash_map[hash_i].push((long int) i * x + j)) return 1;
		}

	for (int i = 0; i < y; i++)
		for (int j = 0; j < x; j++) {
			hash_i = HASH_GRAYSCALE(i_img[i][j]);

			for (unsigned char k = 0; k < 256; k++) {
				if (hash_i >= k && !hash_map[hash_i - k].isEmpty()) {
					if (hash_map[hash_i - k].pop(oi)) return 1;
					ox = GET_X(oi, x); oy = GET_Y(oi, x);
					o_img[oy][ox][0] = i_img[i][j][0];
					o_img[oy][ox][1] = i_img[i][j][1];
					o_img[oy][ox][2] = i_img[i][j][2];
					break;
				} else if (hash_i + k < 256 && !hash_map[hash_i + k].isEmpty()) {
					if (hash_map[hash_i + k].pop(oi)) return 1;
					ox = GET_X(oi, x); oy = GET_Y(oi, x);
					o_img[oy][ox][0] = i_img[i][j][0];
					o_img[oy][ox][1] = i_img[i][j][1];
					o_img[oy][ox][2] = i_img[i][j][2];
					break;
				}
			}

			#if LOG
			count++;
			printf("Processing: %.2f%% completed.\n", ((float) count / tot_size) * 100);
			#endif
		}

	*out_img = (unsigned char *) o_img;

	return 0;
}
