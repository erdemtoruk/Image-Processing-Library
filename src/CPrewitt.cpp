#include "CPrewitt.hpp"
#include <cstring>

char* CPrewitt::name(){
    return (char*)"Prewitt Algorithm";
}

bool CPrewitt::run(){
    if(!this->convertGrayScale())
        return false;

    m_out = m_in->create_empty();
    if(m_out == nullptr){
        std::cout << "Output image could not created!" << std::endl;
        return false;
    }

    int w = m_grayImage->width();
    int h = m_grayImage->height();
    unsigned char* in_buf = m_grayImage->data();

    if(!m_out->alloc(w, h, 1)){
        std::cout << "Output image could not created!" << std::endl;
        return false;
    }
    std::memset(m_out->data(), 0, w * h);

    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {       
            
            long p0 = in_buf[(y - 1) * w + (x - 1)]; // Üst-Sol
            long p1 = in_buf[(y - 1) * w + x];       // Üst-Orta Gx için 0 ile çarpılır, gerek yok ama Gy için lazım
            long p2 = in_buf[(y - 1) * w + (x + 1)]; // Üst-Sağ

            long p3 = in_buf[y * w + (x - 1)];       // Orta-Sol
            long p5 = in_buf[y * w + (x + 1)];       // Orta-Sağ

            long p6 = in_buf[(y + 1) * w + (x - 1)]; // Alt-Sol
            long p7 = in_buf[(y + 1) * w + x];       // Alt-Orta
            long p8 = in_buf[(y + 1) * w + (x + 1)]; // Alt-Sağ

            long sumX = (p2 + p5 + p8) - (p0 + p3 + p6);
            long sumY = (p6 + p7 + p8) - (p0 + p1 + p2);

            long G = std::abs(sumX) + std::abs(sumY);

            if (G > 255) G = 255;

            m_out->data()[y * w + x] = (unsigned char)G;
        }
    }
    return true;
}