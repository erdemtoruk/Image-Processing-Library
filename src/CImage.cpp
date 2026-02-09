#include "CImage.hpp"

CImage::CImage() : m_w(0), m_h(0), m_c(0), m_buf(nullptr) {}

CImage::~CImage() { this->freebuf(); }

int CImage::width() { return this->m_w; }

int CImage::height() { return this->m_h; }

int CImage::channels() { return this->m_c; }

unsigned char* CImage::data() { return this->m_buf; }

bool CImage::alloc(int w, int h, int c) {
    this->freebuf();

    m_w = w;
    m_h = h;
    m_c = c;

    m_buf = new unsigned char[w * h * c];

    return m_buf != nullptr;
}

void CImage::freebuf() {
    if(m_buf == nullptr)
        return;

    delete[] m_buf;
    m_w = 0;
    m_h = 0;
    m_c = 0;
    m_buf = nullptr;
}