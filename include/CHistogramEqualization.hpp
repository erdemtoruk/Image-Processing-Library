#ifndef CHISTOGRAMEQUALIZATION_H
#define CHISTOGRAMEQUALIZATION_H

#include "CImageEnhancement.hpp"

/**
 * @brief Concrete implementation of Histogram Equalization for contrast enhancement.
 * This algorithm improves the global contrast of an image, especially when the usable data
 * of the image is represented by close contrast values.
 * It achieves this by spreading out the most frequent intensity values using the
 * Cumulative Distribution Function (CDF), effectively stretching the dynamic range of the histogram.
 */
class CHistogramEqualization : public CImageEnhancement {
public:
    /**
     * @brief Returns the descriptive name of the algorithm.
     * @return char* "Histogram Equalization"
     */
    virtual char* name() override;

    /**
     * @brief Executes the equalization process.
     * The algorithm follows these statistical steps:
     * 1. Calculate the histogram.
     * 2. Compute the Cumulative Distribution Function (CDF) of the histogram.
     * 3. Normalize the CDF to match the image's dynamic range.
     * 4. Map the original pixel values to new values using the normalized CDF.
     * 
     * @return true If the contrast enhancement is applied successfully.
     */
    virtual bool run() override; 
};

#endif