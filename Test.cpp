#include "image.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <string>


using namespace std;

// compting  LBP value of a pixel
Byte ComputeLBP(const GrayscaleImage& img, int x, int y) {
    Byte center_pixel = img.Get(x, y); //getting the center pixel value 
    Byte code = 0; //LBP code intialized to 0 

    //comparing the center pixel with its 8 neighbors then computing the code 
    code |= (img.Get(x - 1, y - 1) > center_pixel) << 7;
    code |= (img.Get(x, y - 1) > center_pixel) << 6;
    code |= (img.Get(x + 1, y - 1) > center_pixel) << 5;
    code |= (img.Get(x + 1, y) > center_pixel) << 4;
    code |= (img.Get(x + 1, y + 1) > center_pixel) << 3;
    code |= (img.Get(x, y + 1) > center_pixel) << 2;
    code |= (img.Get(x - 1, y + 1) > center_pixel) << 1;
    code |= (img.Get(x - 1, y) > center_pixel) << 0;

    return code;
}

// applying the LBP to an image 
GrayscaleImage ApplyLBP(const GrayscaleImage& img) {
    int width = img.GetWidth();     //  width of the input image
    int height = img.GetHeight();   // height of the input image
    GrayscaleImage lbpImage(width, height);  // creating a LBP image with the same dimensions (256,256) in my case

    // going through each pixel in the image except for the border pixels
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            
            lbpImage(x, y) = ComputeLBP(img, x, y);// LBP value for the current pixel and assign it to the corresponding pixel in the LBP image
        }
    }

    return lbpImage;  // transformed image
}

// function computing a histogram for a LBP images after applying the LBP to images to compare betweeen different textures
vector<int> ComputeHistogram(const GrayscaleImage& lbpImage) {
    vector<int> histogram(256, 0);  // histogram with 256 bins each is set to 0

    int width = lbpImage.GetWidth();   // width of the LBP image
    int height = lbpImage.GetHeight(); // height of the LBP image

    
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Byte lbpValue = lbpImage(x, y);  //  LBP value of the current pixel
            histogram[lbpValue]++;           // the corresponding bin in the histogram
        }
    }

    return histogram;  // computed histogram
}


// function computing the (Manhattan distance) between two histograms subtracting each value then taking abs and summing them
int ComputeManhattanDistance(const vector<int>& hist1, const vector<int>& hist2) {
    int distance = 0; // distance intailized to 0 
    for (size_t i = 0; i < hist1.size(); ++i) { // bins of the histogram  
        distance += abs(hist1[i] - hist2[i]); // calculating the abs difference and then added to distance
    }
    return distance; // computed Manhattan distance 
}

// classifier for the test images using the  (Nearest Neighbor) 
string ClassifyImage(const GrayscaleImage& testImage, const vector<pair<string, vector<int>>>& trainingData) {
   
    GrayscaleImage lbpTestImage = ApplyLBP(testImage); // applying the LBP to the test image 
    
    vector<int> testHist = ComputeHistogram(lbpTestImage); //histogram of the transformed LBP test image
    
    int minDistance = INT_MAX; // minimum distance to the maximum possible value for final desicion
   
    string bestMatch; // storing the best match category

    for (const auto& data : trainingData) { //  training data entry for the training data
        int distance = ComputeManhattanDistance(testHist, data.second); // Manhattan distance between the test histogram and the current training histogram
        if (distance < minDistance) { // updating the minimum distance and best match if a closer match is found 
            minDistance = distance;
            bestMatch = data.first;
        }
    }

    return bestMatch; // best match 
}

int main() {
    
    // loading the grayscale images u could also use ColorImage then convert it in the system which i used the same libary for doing such a task 
    vector<pair<string, vector<int>>> trainingData;

    // the training data used for the texture task 2 different objects (apple,banana)
    GrayscaleImage apple1, apple2, apple3, apple4, banana1, banana2;
    apple1.Load("gray_apple_1.png");
    apple2.Load("gray_apple_2.png");
    apple3.Load("gray_apple_3.png");
    apple4.Load("gray_apple_4.png");
    banana1.Load("gray_banana_1.png");
    banana2.Load("gray_banana_2.png");

    // converting the images to LBP -> computing the  histograms for each 
    GrayscaleImage lbpApple1 = ApplyLBP(apple1);
    GrayscaleImage lbpApple2 = ApplyLBP(apple2);
    GrayscaleImage lbpApple3 = ApplyLBP(apple3);
    GrayscaleImage lbpApple4 = ApplyLBP(apple4);
    GrayscaleImage lbpBanana1 = ApplyLBP(banana1);
    GrayscaleImage lbpBanana2 = ApplyLBP(banana2);

    vector<int> histApple1 = ComputeHistogram(lbpApple1);
    vector<int> histApple2 = ComputeHistogram(lbpApple2);
    vector<int> histApple3 = ComputeHistogram(lbpApple3);
    vector<int> histApple4 = ComputeHistogram(lbpApple4);
    vector<int> histBanana1 = ComputeHistogram(lbpBanana1);
    vector<int> histBanana2 = ComputeHistogram(lbpBanana2);

    trainingData.push_back({ "apple", histApple1 });
    trainingData.push_back({ "apple", histApple2 });
    trainingData.push_back({ "apple", histApple3 });
    trainingData.push_back({ "apple", histApple4 });
    trainingData.push_back({ "banana", histBanana1 });
    trainingData.push_back({ "banana", histBanana2 });

    // loading the test image to classify 
    GrayscaleImage testImage;
    testImage.Load("gray_testapple.png");

    // classifying the test image for result 
    string result = ClassifyImage(testImage, trainingData);
    cout << "The test image is classified as: " << result << endl;
    cout << "Press Enter to exit";
    cin.get();

     // **NOTE**: In my system, the images should be resized to a max dimension of 255 x 255 pixels.
    // important to make sure correct histogram comparison, as the LBP operation generates an 8-bit value (0-255) for each pixel.



    return 0;
}
