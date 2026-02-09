#ifndef CEDGEDETECTION_HPP
#define CEDGEDETECTION_HPP

#include "CImageProcessing.hpp"

/**
 * @brief Abstract base class for all Edge Detection algorithms.
 * This class acts as an intermediate layer between the generic CImageProcessing
 * interface and specific detectors (like Sobel, Canny, Prewitt).
 * Its primary responsibility is to provide common utility functions, specifically
 * converting the input image to grayscale, as edge detection mathematics
 * typically operate on intensity (luminance) channels rather than RGB.
 */
class CEdgeDetection : public CImageProcessing{
protected:
    /**
     * @brief Internal buffer to hold the grayscale version of the input image.
     * Derived classes (Sobel, Canny) use this image for gradient calculations
     * instead of the original RGB image.
     */
    CImage* m_grayImage;

    /**
     * @brief Converts the main input image into grayscale format.
     * This helper function allocates memory for m_grayImage and populates it
     * based on standard luminance formulas. It is designed to be called internally
     * by derived classes before they start their specific algorithms.
     * @return true If conversion is successful.
     * @return false If the source image is null.
     */
    virtual bool convertGrayScale();

public:
    /**
     * @brief Default Constructor.
     * Initializes the internal m_grayImage pointer to nullptr for safety.
     */
    CEdgeDetection();

    /**
     * @brief Virtual Destructor.
     * Crucial for memory management. It ensures that the m_grayImage buffer
     * is properly deleted when a derived edge detector object is destroyed,
     * preventing memory leaks.
     */
    virtual ~CEdgeDetection();
};

#endif