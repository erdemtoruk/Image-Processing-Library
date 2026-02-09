#include "CGaussian.hpp"
#include <vector>
#include <cmath>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

char* CGaussian::name() {
    return (char*)"Noise Removal: Gaussian";
}

bool CGaussian::run() {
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
    std::vector<double> kernel(m_kernel_size * m_kernel_size);
    double sum = 0.0;

    for (int y = -k; y <= k; y++) {
        for (int x = -k; x <= k; x++) {
            double exponent = -(x*x + y*y) / (2.0 * m_sigma * m_sigma);
            double value = std::exp(exponent) / (2.0 * M_PI * m_sigma * m_sigma);
            
            kernel[(y + k) * m_kernel_size + (x + k)] = value;
            sum += value;
        }
    }

    for (int i = 0; i < kernel.size(); i++) {
        kernel[i] /= sum;
    }

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            
            for (int ch = 0; ch < c; ch++) {
                double pixelVal = 0.0;

                for (int ky = -k; ky <= k; ky++) {
                    for (int kx = -k; kx <= k; kx++) {
                        
                        int ny = y + ky;
                        int nx = x + kx;

                        if (nx >= 0 && nx < w && ny >= 0 && ny < h) {
                            int idx = (ny * w + nx) * c + ch;
                            
                            double weight = kernel[(ky + k) * m_kernel_size + (kx + k)];
                            pixelVal += in_buf[idx] * weight;
                        }
                    }
                }

                int outIdx = (y * w + x) * c + ch;
                
                if (pixelVal > 255) pixelVal = 255;
                if (pixelVal < 0) pixelVal = 0;
                
                m_out->data()[outIdx] = (unsigned char)pixelVal;
            }
        }
    }

    return true;
}