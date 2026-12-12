#include<stdio.h>
#include"utils.h"
#include"algo.h"

#define STBI_FAILURE_USERMSG

#define STB_IMAGE_IMPLEMENTATION
#include"stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include"stb_image_write.h"

/*
REMEMBER:
	- General rule followed throughout the program for user define funcs.
	0 - for no error. 1 - for error.
*/

int main(int argc, char **argv) {
	char *i_img_path, *t_img_path, *o_img_path = NULL;
	unsigned char *i_img, *t_img, *o_img;
	int ix, iy, tx, ty, chan;

	if (argc < 3) {
		printf("Please provide input and target images' paths!\n");
		return 1;
	}

	i_img_path = argv[1];
	t_img_path = argv[2];
	if (argc > 3) o_img_path = argv[3];

	i_img = stbi_load(i_img_path, &ix, &iy, &chan, 3); // 3 for 3 channels -> r, g, b
	t_img = stbi_load(t_img_path, &tx, &ty, &chan, 3);

	if (!i_img) {
		printf("Error opening the input image!\n");
		printf("%s\n", stbi_failure_reason());
		return 1;
	} else if (!t_img) {
		printf("Error opening the target image!\n");
		printf("%s\n", stbi_failure_reason());
		return 1;
	}

	printf("Truncating image...\n");
	truncate_img(i_img, t_img, &ix, &iy, &tx, &ty);
	printf("Finished truncating!\n");

	if (first_fit(i_img, t_img, &o_img, tx, ty)) {
		printf("Something went wrong while converting!\n");
		return 1;
	}

	if (!stbi_write_png(o_img_path ? o_img_path : "output.png", tx, ty, 3, o_img, tx * 3)) {
		printf("Error writing output file!\n");
		printf("%s\n", stbi_failure_reason());
		return 1;
	}
}
