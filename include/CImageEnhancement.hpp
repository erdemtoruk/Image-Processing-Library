#ifndef CIMAGEENHANCEMENT_HPP
#define CIMAGEENHANCEMENT_HPP

#include "CImageProcessing.hpp"

/**
 * @brief Abstract base class for Image Enhancement algorithms.
 * This class categorizes algorithms designed to improve the visual quality,
 * contrast, or clarity of an image.
 */
class CImageEnhancement : public CImageProcessing{
protected:
    /**
     * @brief A separate buffer to hold the grayscale version of the image.
     * Algorithms like Histogram Equalization manipulate this intensity map
     * rather than the complex RGB channels directly.
     */
    CImage* m_grayImage;

    /**
     * @brief Converts the primary RGB input into a grayscale intensity map.
     * This utility function is called by derived classes to populate m_grayImage.
     * It uses standard luminance weights to
     * represent human perception of brightness.
     * @return true If the conversion and allocation are successful.
     */
    virtual bool convertGrayScale();

public:
    /**
     * @brief Default Constructor.
     * Initializes pointers to ensure safety before allocation.
     */
    CImageEnhancement();

    /**
     * @brief Virtual Destructor.
     * Handles the cleanup of the intermediate m_grayImage buffer.
     * Proper destruction here is vital to prevent memory leaks when processing
     * multiple images in a loop.
     */
    virtual ~CImageEnhancement();
};

#endif