#ifndef CNOISEREMOVAL_HPP
#define CNOISEREMOVAL_HPP

#include "CImageProcessing.hpp"

/**
 * @brief Abstract base class for Noise Removal algorithms.
 * This class serves as a categorization layer for algorithms that perform
 * "Spatial Filtering" to reduce image noise.
 * It manages the common property `m_kernel_size`, which defines the
 * dimensions of the sliding window used in convolution or ranking operations.
 */
class CNoiseRemoval : public CImageProcessing{
protected:
    /**
     * @brief The size of the square kernel (e.g., 3 for a 3x3 matrix).
     * This value determines the "strength" of the filtering.
     */
    int m_kernel_size;

public:
    /**
     * @brief Constructor.
     * @param kernel_size The dimension of the filter window.
     * Larger kernels affect a wider area but are computationally more expensive.
     */
    CNoiseRemoval(int kernel_size);

    /**
     * @brief Virtual Destructor.
     * Standard cleanup for the base class.
     */
    virtual ~CNoiseRemoval();
};

#endif