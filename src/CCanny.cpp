#include "CCanny.hpp"
#include <cstring>
#include <cmath>

char* CCanny::name(){
    return (char*)"Canny Algorithm";
}

bool CCanny::run(){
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

    float* G = new float[w * h];
    float* angles = new float[w * h];
    std::memset(G, 0, w * h * sizeof(float));
    std::memset(angles, 0, w * h * sizeof(float));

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

            long gX = (p2 + 2 * p5 + p8) - (p0 + 2 * p3 + p6);
            long gY = (p6 + 2 * p7 + p8) - (p0 + 2 * p1 + p2);

            G[y*w + x] = std::sqrt((float)(gX*gX + gY*gY));

            float angle = std::atan2((float)gY, (float)gX) * 180.0 / M_PI;
            
            if (angle < 0) angle += 180;
            
            angles[y*w + x] = angle;

            m_out->data()[y * w + x] = (unsigned char) G[y * w + x];
        }
    }
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            float angle = angles[y*w + x];
            float mag = G[y*w + x];
            
            // Komşuların değerlerini tutacak değişkenler
            float q = 255;
            float r = 255;

            // Açıyı 4 ana yöne yuvarla (0, 45, 90, 135)
            
            // 0 Derece (Yatay Çizgi - Dikey Kenar): Sol ve Sağ komşuya bak
            if ((angle >= 0 && angle < 22.5) || (angle >= 157.5 && angle <= 180)) {
                q = G[y*w + (x+1)]; // Sağ
                r = G[y*w + (x-1)]; // Sol
            }
            // 45 Derece (Çapraz): Sağ-Üst ve Sol-Alt komşuya bak
            else if (angle >= 22.5 && angle < 67.5) {
                q = G[(y-1)*w + (x+1)]; // Sağ-Üst
                r = G[(y+1)*w + (x-1)]; // Sol-Alt
            }
            // 90 Derece (Dikey Çizgi - Yatay Kenar): Üst ve Alt komşuya bak
            else if (angle >= 67.5 && angle < 112.5) {
                q = G[(y-1)*w + x];     // Üst
                r = G[(y+1)*w + x];     // Alt
            }
            // 135 Derece (Ters Çapraz): Sol-Üst ve Sağ-Alt komşuya bak
            else if (angle >= 112.5 && angle < 157.5) {
                q = G[(y-1)*w + (x-1)]; // Sol-Üst
                r = G[(y+1)*w + (x+1)]; // Sağ-Alt
            }

            // Eğer benim değerim (mag), komşularım (q ve r) den büyükse, ben kenarım!
            if (mag >= q && mag >= r) {
                 // Basit bir eşikleme (Threshold) de yapalım, gürültü girmesin.
                 // 20-30 arası bir değer genelde iyidir.
                 if (mag > 20)
                     m_out->data()[y*w + x] = (mag > 255) ? 255 : (unsigned char)mag;
                 else 
                     m_out->data()[y*w + x] = 0;
            }else 
                m_out->data()[y*w + x] = 0;
            
        }
    }
    delete[] G;
    delete[] angles;
    return true;
}