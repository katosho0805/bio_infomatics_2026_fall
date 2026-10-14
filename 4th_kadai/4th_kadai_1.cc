#include "image.hpp"

typedef unsigned char uchar;

int main(void){
    Image sample("sample.png");
    Image negative_image(sample.w, sample.h, 3);

    for (int y = 0; y < sample.h; y++){
        for (int x = 0; x < sample.w; x++){
            for(int c = 0; c < sample.ch; c++){
                uchar v = sample.GetPixel(y, x, c);
                v = 255-v;
                negative_image.SetPixel(y, x, c, v);
            }
        }
    }

    negative_image.save("negative.png");
    return 0;
}