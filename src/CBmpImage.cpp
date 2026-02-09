#include "CBmpImage.hpp"
#include "stb_image.h"
#include "stb_image_write.h"

bool CBmpImage::load(std::string path) {
    int w, h, c;
    
    unsigned char* temp_data = stbi_load(path.c_str(), &w, &h, &c, 3); 
    
    if (temp_data == nullptr) {
        std::cout << "Error: File could not be loaded -> " << path << std::endl;
        return false;
    }

    if (!alloc(w, h, 3)) {
        std::cout << "Error: Memory Allocation Fails!" << std::endl;
        stbi_image_free(temp_data);
        return false;
    }
    
    size_t size = w * h * 3;
    
    for (size_t i = 0; i < size; i++)
        m_buf[i] = temp_data[i];

    stbi_image_free(temp_data);
    
    return true;
}

bool CBmpImage::save(std::string path) {
    if (m_buf == nullptr)
        return false;

    int result = stbi_write_bmp(path.c_str(), m_w, m_h, m_c, m_buf);
    
    return (result != 0);
}

 CImage* CBmpImage::create_empty(){
    return new CBmpImage();
 }