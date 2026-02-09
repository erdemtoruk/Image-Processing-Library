#include "CMedian.hpp"
#include <vector>
#include <algorithm>
#include <iostream>

char* CMedian::name() {
    return (char*)"Noise Removal: Median";
}

bool CMedian::run() {
    if (m_in == nullptr) return false;

    m_out = m_in->create_empty();
    if(m_out == nullptr){
        std::cout << "Output image could not created!" << std::endl;
        return false;
    }

    int w = m_in->width();
    int h = m_in->height();
    int c = m_in->channels();
    unsigned char* in_buf = m_in->data();

    if(!m_out->alloc(w, h, c)){
        std::cout << "Output image could not created!" << std::endl;
        return false;
    }
    
    int k = m_kernel_size / 2;

    std::vector<unsigned char> window;
    window.reserve(m_kernel_size * m_kernel_size);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            
            for (int ch = 0; ch < c; ch++) {
                
                window.clear(); 

                for (int ky = -k; ky <= k; ky++) {
                    for (int kx = -k; kx <= k; kx++) {
                        
                        int ny = y + ky;
                        int nx = x + kx;

                        if (nx >= 0 && nx < w && ny >= 0 && ny < h) {
                            int idx = (ny * w + nx) * c + ch;
                            window.push_back(in_buf[idx]);
                        }
                    }
                }

                std::sort(window.begin(), window.end());

                int middleIndex = window.size() / 2;
                
                int currentIdx = (y * w + x) * c + ch;
                m_out->data()[currentIdx] = window[middleIndex];
            }
        }
    }

    return true;
}