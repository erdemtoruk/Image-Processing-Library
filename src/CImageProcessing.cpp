#include "CImageProcessing.hpp"

CImageProcessing::CImageProcessing() : m_in(nullptr), m_out(nullptr){}

CImageProcessing::~CImageProcessing(){
    if(m_out != nullptr){
        delete m_out;
        m_out = nullptr;
    }
}

void CImageProcessing::setInput(CImage* in){ m_in = in; }

CImage* CImageProcessing::getOutput(){
    return m_out;
}