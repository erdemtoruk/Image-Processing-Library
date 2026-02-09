#include "CNoiseRemoval.hpp"

CNoiseRemoval::CNoiseRemoval(int kernel_size) : m_kernel_size(kernel_size % 2 ? kernel_size : kernel_size++), CImageProcessing() {}

CNoiseRemoval::~CNoiseRemoval(){
    if(m_out != nullptr){
        delete m_out;
        m_out = nullptr;
    }
}