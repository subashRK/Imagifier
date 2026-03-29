#include<stdio.h>
#include"utils.h"

#define STB_IMAGE_IMPLEMENTATION
#include"stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include"stb_image_write.h"

int main(int argc, char **argv) {
	char *i_img_path, *t_img_path;
	unsigned char *i_img, *t_img;
	int ix, iy, tx, ty, chan;

	if (argc < 3) {
		printf("Please provide input and target images' paths!\n");
		return 1;
	}

	i_img_path = argv[1];
	t_img_path = argv[2];

	i_img = stbi_load(i_img_path, &ix, &iy, &chan, 3); // 3 for 3 channels -> r, g, b
	t_img = stbi_load(t_img_path, &tx, &ty, &chan, 3);

	if (!i_img) {
		printf("Error opening the input image!\n");
		return 1;
	} else if (!t_img) {
		printf("Error opening the target image!\n");
		return 1;
	}

	truncate_img(i_img, t_img, &ix, &iy, &tx, &ty);

	if (!stbi_write_png("test.png", tx, ty, 3, t_img, tx * 3)) {
		printf("Error writing output file!\n");
		printf("%s\n", stbi_failure_reason());
		return 0;
	}
}
