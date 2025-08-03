#include <math.h>
#include "helpers.h"
#include <stdio.h>
typedef uint8_t BYTE;

// Convert image to grayscale

void switchrgb(int i, int j, int width, RGBTRIPLE image[i][width]);
int caseIndex(int i, int j, int height, int width);
RGBTRIPLE rgbsum(int rowcase, int colcase, int i, int j, int height, int width , RGBTRIPLE image[height][width]);
void pixelPlaceBlured(int situation, int i, int j, int height, int width , RGBTRIPLE image[height][width]);
void pixelPlaceEdge(int situation, int i, int j, int height, int width , RGBTRIPLE image[height][width]);
RGBTRIPLE rgbedge(RGBTRIPLE pixel[3][3]);
void setdefault(RGBTRIPLE pixel[3][3]);

int GXGY(RGBTRIPLE pixel[3][3], char key, char direction);




void grayscale(int height, int width, RGBTRIPLE image[height][width])
{

    // so you take each pixel get its r g b and get an ave.. then replave all r g , with that avg thats a grey scale...

    // to get thid done get the r, g , b.. we vahe the image height widgth 2d arry,, thats of type rgbtriple..
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int red = image[i][j].rgbtRed;
            int green = image[i][j].rgbtGreen;
            int blue = image[i][j].rgbtBlue;

            int avg = round((red + green + blue) / 3.0);

            image[i][j].rgbtRed = image[i][j].rgbtGreen = image[i][j].rgbtBlue = avg;
        }
    }
}


// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // so what happens with reflection is... that the the columns get inverted.... and the rows stay same... ye so get each row...
    // in that get each col... yoikn 1st and last 2... replace themmm and repeat this..
    // make a seperate fx --> switcher .. takes rgb and switch
    for (int i = 0; i < height; i++){
        for (int j = 0; j < width / 2; j++){
            switchrgb(i,j, width, image);
        }
    }
    return;
}

void switchrgb(int i, int j, int width, RGBTRIPLE image[i][width]) {
    RGBTRIPLE temp = image[i][j];
    image[i][j] = image[i][width - j - 1];
    image[i][width - j - 1] = temp;
}



// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE bluredmatrix[3][3];


    // okay ive essentially made a 3 x 3 matrix of 0s...

    // now check which is the case for img i j ...
    // left up orner
    // left down corner
    // right up corner
    // right down corner
    // ist or last row
    // start or end of width

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++ ){
            // you take each element and check which case it belongs to.. accordingly make the switch
            int situation = caseIndex(i, j, height, width);
            pixelPlaceBlured(situation, i, j, height, width, image);
        }
    }

    return;
}



void pixelPlaceBlured(int situation, int i, int j, int height, int width , RGBTRIPLE image[height][width]){
    switch (situation){
        case (0):
            // upper left... here matrix will only be considered for 2 X 2 and 0,0 will be in 1,1

            image[i][j] = rgbsum(2,2,i,j, height, width,image);
            break;
        case 1:
            //Upper right same as upper left but reversed

            image[i][j] = rgbsum(2,2,i,j, height, width,image);
            break;
        case 2:
            // anywhere in 1st row but corners.
            image[i][j] = rgbsum(2,3,i,j, height, width,image);
            break;
        case 3:
            // lower right
            image[i][j] = rgbsum(2,2,i,j, height, width,image);
            break;
        case 4:
            // lower left
            image[i][j] = rgbsum(2,2,i,j, height, width,image);
            break;
        case 5:
            // last row not corners..
            image[i][j] = rgbsum(2,3,i,j, height, width,image);
            break;
        case 6:
            // somewhere in left edge.
            image[i][j] = rgbsum(3,2,i,j, height, width,image);
            break;
        case 7:
            // somewhere in right edge.
            image[i][j] = rgbsum(3,2,i,j, height, width,image);
            break;
        case 8:
            // somewhere in between.
            image[i][j] = rgbsum(3,3,i,j, height, width,image);
            break;

    }
    return;

}

int caseIndex(int i, int j, int height, int width){
    if ((i - 1) <= 0){// -1
        // its in 1st row..
        if ((j - 1 )< 0){
            // its upper left corner...
            return 0;
        }
        if ((j + 1) >= width){

            // its upper right ...
            return 1;
        }
        // it in 1st row somewhere in between..
        return 2;  // somewhere in 1st rown not corners..
    } else if ( (i + 1) >= height ){ //check for bottom and bottom corners..
        if( j + 1 > width ){
            return 3; // lower right
        }
        if (j - 1 <= 0){
            return 4;// lower left
        }

        return 5; // bottom row not corners..

    }else  {
        // not in 1st row or last row
        if (j - 1 <= 0){
            // its not in 1st row but j is less than 1.. it means left edge..
            return 6; // somewhere in left edge
        }
        if ((j + 1 ) >= width){
            // its in right edge..
            return 7;  // somewhere in right edge
        }

        return 8;// somewhere in between
    }
}


RGBTRIPLE rgbsum(int rowcase, int colcase, int i, int j,int height, int width, RGBTRIPLE image[height][width]){
    int redSum = 0, greenSum = 0, blueSum = 0, count = 0;

    RGBTRIPLE temp;

    for (int di = 0; di < rowcase; di++) {
        for (int dj = 0; dj < colcase; dj++) {
            redSum += image[i + di][j + dj].rgbtRed;
            greenSum += image[i + di][j + dj].rgbtGreen;
            blueSum += image[i + di][j + dj].rgbtBlue;
            count++;
        }
    }
    temp.rgbtRed = redSum / count;
    temp.rgbtBlue = blueSum/ count;
    temp.rgbtGreen = greenSum / count;

    return temp;
}

// I should enclouse the switch in a fx as Ill implement the same here... in edges..


// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // there are 2 kernals -- for x axis and y axis.. Gx Gy
    // we compute 2 values for each pixel's each colour channel
    //     we take the original red values of 9 pixels that make a box around pixel ij  pultiply them with Gx and then Gy and get their sum.

    // loop through each pixel.. get its situation and furtehr what case it curresponds to.. call pixelPlaceEdge and in switch statements compute the values and replace them...

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++ ){
            // you take each element and check which case it belongs to.. accordingly make the switch
            int situation = caseIndex(i, j, height, width);
            pixelPlaceEdge(situation, i, j, height, width, image);
        }
    }

    return;
}




void pixelPlaceEdge(int situation, int i, int j, int height, int width , RGBTRIPLE image[height][width]){
    RGBTRIPLE pixel[3][3];
    setdefault(pixel);

    int itemp = i;
    int jtemp = j;


    switch (situation){
        case (0):
            // upper left... here matrix will only be considered for 2 X 2 and 0,0 will be in 1,1


            // here if its top left ... its gonna be
            // 0 0 0
            // 0 a s
            // 0 s s
            for (int ii = 1; ii < 3;ii++){
                for (int jj = 1; jj < 3; jj++){
                    pixel[ii][jj] = image[itemp][jtemp];
                    jtemp++;
                }
                jtemp = j;
                itemp++;
            }
            itemp = i;
            jtemp = j;
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 1:
        // ------------------------------------------------------------
            //Upper right same as upper left but reversed
            // top left means..
            // 0 0 0
            // s a 0
            // s s 0
            itemp = i;
            jtemp = j - 1;
            for (int ii = 1; ii < 3;ii++){
                for (int jj = 0; jj < 2; jj++){
                    pixel[ii][jj] = image[itemp][jtemp];
                    jtemp++;
                }
                jtemp = j;
                itemp++;
            }
            itemp = i;
            jtemp = j;
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 2:
            // anywhere in 1st row but corners.
            // in 1st row mean
            // 0 0 0
            // s a s
            // s s s
            itemp = i;
            jtemp = j - 1;
            for (int ii = 1; ii < 3; ii++) {
                jtemp = j - 1;
                for (int jj = 0; jj < 3; jj++) {
                    pixel[ii][jj] = image[itemp][jtemp + jj];
                }
                itemp++;
            }
            itemp = i;
            jtemp = j;
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 3:
            // lower right
            // s s 0
            // s a 0
            // 0 0 0
            itemp = i - 1; //if i was 1 now its 0
            jtemp = j - 1; //if j was 1 now its 0
            for (int ii = 0; ii < 2;ii++){
                for (int jj = 0; jj < 2; jj++){
                    pixel[ii][jj] = image[itemp][jtemp];
                    jtemp++;
                }
                jtemp = j - 1;
                itemp++;
            }
            itemp = i;
            jtemp = j;
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 4:
            // lower left

            // 0 s s
            // 0 a s
            // 0 0 0
            itemp = i - 1;
            for (int ii = 0; ii < 2; ii++){
                for (int jj = 1; jj < 3; jj++){
                    pixel[ii][jj] = image[itemp][jtemp];
                    jtemp++;
                }
                jtemp = j;
                itemp++;
            }
            itemp = i;
            jtemp = j;
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 5:
            // last row not corners..

            // s s s
            // s a s
            // 0 0 0

            itemp = i - 1;
            jtemp = j - 1;
            for (int ii = 0; ii < 2; ii++) {
                for (int jj = 0; jj < 3; jj++) {
                    if (itemp + ii >= 0 && itemp + ii < height && jtemp + jj >= 0 && jtemp + jj < width){
                        pixel[ii][jj] = image[itemp + ii][jtemp + jj];
                    }
                }
            }

            itemp = i;
            jtemp = j;
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 6:
            // somewhere in left edge.

            // 0 s s
            // 0 a s
            // 0 s s

            itemp = i - 1;              // row above centre
            jtemp = j;                  // j == 0
            for (int ii = 0; ii < 3; ii++) {
                for (int jj = 1; jj < 3; jj++) {
                    pixel[ii][jj] = image[itemp + ii][jtemp + jj - 1];
                }
            }
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 7:
            // somewhere in right edge.

            // s s 0
            // s a 0
            // s s 0

            itemp = i - 1;
            jtemp = j - 1;              // one col left of right edge
            for (int ii = 0; ii < 3; ii++) {
                for (int jj = 0; jj < 2; jj++) {       // jj = 0,1
                    pixel[ii][jj] = image[itemp + ii][jtemp + jj];
                }
            }
            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;
        case 8:
            // somewhere in between.
            // s s s
            // s a s
            // s s s

            itemp = i - 1;
            jtemp = j - 1;
            for (int ii = 0; ii < 3; ii++) {
                for (int jj = 0; jj < 3; jj++) {
                    pixel[ii][jj] = image[itemp + ii][jtemp + jj];
                }
            }

            image[i][j] = rgbedge(pixel);
            setdefault(pixel);
            break;

    }
    return;

}

RGBTRIPLE rgbedge(RGBTRIPLE pixel[3][3]){



//  so whats its doing is getting the size of matrix acc to given index sizes.. but what ill do is make 2 matrixes.. and call this thwics.. and run it agagin
// the problem ins left edge and right edge was treated in similar fashion but here the positio matters.
// i need to get a temp 3x3 matrix.. thats the input and acc to the case its filled up else its 0..
// then get it as argument and do calculation on it here get the sum.. get sq rooot and add it in img ij.
// so ill recieve each pixel as an array.. i need to get each colour chanel multiply it twice.. with gy an dgx and sq them.. this will get you new colour chanel...

    RGBTRIPLE temp;

    int red = round(sqrt(pow(GXGY(pixel, 'r', 'y'), 2) + pow(GXGY(pixel, 'r', 'x'), 2)));
    temp.rgbtRed = red > 255 ? 255 : red;

    int blue = round(sqrt(pow(GXGY(pixel, 'b', 'y'), 2) + pow(GXGY(pixel, 'b', 'x'), 2)));
    temp.rgbtBlue = blue > 255 ? 255 : blue;

    int green = round(sqrt(pow(GXGY(pixel, 'g', 'y'), 2) + pow(GXGY(pixel, 'g', 'x'), 2)));
    temp.rgbtGreen = green > 255 ? 255 : green;


    return temp;
}

void setdefault(RGBTRIPLE pixel[3][3]){
    RGBTRIPLE defaultValue;
    defaultValue.rgbtRed = 0;
    defaultValue.rgbtBlue = 0;
    defaultValue.rgbtGreen = 0;

    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            pixel[i][j] = defaultValue;
        }
    }
    return;
}


int GXGY(RGBTRIPLE pixel[3][3], char key, char direction){
    int Gx[3][3] = {{-1, 0, 1},
                    {-2, 0, 2},
                    {-1, 0, 1}};

    int Gy[3][3] = {{-1, -2, -1},
                    {0, 0, 0},
                    {1, 2, 1}};

    int multiple[3][3];

    int sum = 0;

    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3;j++){
            if (direction == 'x'){
                if (key == 'r'){
                sum = sum + (Gx[i][j] * pixel[i][j].rgbtRed);

                } else if (key == 'b'){
                    sum = sum + (Gx[i][j] * pixel[i][j].rgbtBlue);

                } else if (key == 'g'){
                    sum = sum + (Gx[i][j] * pixel[i][j].rgbtGreen);
                }
            } else if(direction == 'y'){
                if (key == 'r'){
                    sum = sum + (Gy[i][j] * pixel[i][j].rgbtRed);

                } else if (key == 'b'){
                    sum = sum + (Gy[i][j] * pixel[i][j].rgbtBlue);

                } else if (key == 'g'){
                    sum = sum + (Gy[i][j] * pixel[i][j].rgbtGreen);
                }
            }
        }
    }
    return sum;
}

