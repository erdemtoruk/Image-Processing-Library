#include "CImageEnhancement.hpp"

CImageEnhancement::CImageEnhancement() : m_grayImage(nullptr), CImageProcessing() {}

CImageEnhancement::~CImageEnhancement(){
    if(m_out != nullptr){
        delete m_out;
        m_out = nullptr;
    }

    if(m_grayImage != nullptr){
        delete m_grayImage;
        m_grayImage = nullptr;
    }
}


bool CImageEnhancement::convertGrayScale(){
   if(m_grayImage != nullptr)
        delete m_grayImage;

    m_grayImage = m_in->create_empty();
    if(m_grayImage == nullptr){
        std::cout << "GrayScale image could not created!" << std::endl;
        return false;
    }

    if(!m_grayImage->alloc(m_in->width(), m_in->height(), 1)){
        std::cout << "GrayScale image could not created!" << std::endl;
        return false;
    }
    
    unsigned char* in_buf = m_in->data();
    int pixel_num = m_in->width() * m_in->height();

    if(m_in->channels() == 3){
        // RGB to GrayScale
        for (int i = 0; i < pixel_num; i++) {
            unsigned char R = in_buf[i * 3 + 0];
            unsigned char G = in_buf[i * 3 + 1];
            unsigned char B = in_buf[i * 3 + 2];

            long gray_value = ((R * 299) + (G * 587) + (B * 114)) / 1000;

            m_grayImage->data()[i] = (unsigned char)gray_value;
        }
    }
    else if(m_in->channels() == 1){
        // GrayScale to GrayScale
        for (int i = 0; i < pixel_num; i++)
            m_grayImage->data()[i] = in_buf[i];
    }
    else{
        std::cout << "Unexpected Format" << std::endl;
        return false;
    }

    return true;
}