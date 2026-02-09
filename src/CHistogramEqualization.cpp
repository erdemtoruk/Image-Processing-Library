#include "CHistogramEqualization.hpp"
#include <cstring>
#include <iostream>

char* CHistogramEqualization::name() {
    return (char*)"Histogram Equalization";
}

bool CHistogramEqualization::run() {
    if (!(convertGrayScale()))
        return false;
        
    int w = m_grayImage->width();
    int h = m_grayImage->height();
    int totalPixels = w * h;
    unsigned char* in_buf = m_grayImage->data();

    m_out = m_in->create_empty();
    if(m_out == nullptr){
        std::cout << "Output image could not created!" << std::endl;
        return false;
    }

    if(!m_out->alloc(w, h, 1)){
        std::cout << "Output image could not created!" << std::endl;
        return false;
    }
    std::memset(m_out->data(), 0, w * h);

    int histogram[256];
    std::memset(histogram, 0, sizeof(int) * 256);

    for (int i = 0; i < totalPixels; i++)
        histogram[in_buf[i]]++;

    int cdf[256];
    cdf[0] = histogram[0];
    for (int i = 1; i < 256; i++)
        cdf[i] = cdf[i - 1] + histogram[i];

    int cdf_min = 0;
    for (int i = 0; i < 256; i++) {
        if (cdf[i] > 0) {
            cdf_min = cdf[i];
            break;
        }
    }
    
    unsigned char map[256];

    float div = (float)(totalPixels - cdf_min);
    if (div == 0) div = 1.0f; 
    
    float scale = 255.0f / div;

    for (int i = 0; i < 256; i++) {
        float val = (float)(cdf[i] - cdf_min) * scale;
        if (val < 0) val = 0;
        if (val > 255) val = 255;
        map[i] = (unsigned char)val;
    }

    for (int i = 0; i < totalPixels; i++) {
        m_out->data()[i] = map[in_buf[i]];
    }
    
    return true;
}