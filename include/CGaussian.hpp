#ifndef CGAUSSIAN_HPP
#define CGAUSSIAN_HPP

#include "CNoiseRemoval.hpp"

/**
 * @brief Concrete implementation of the Gaussian Smoothing Filter.
 * The Gaussian filter uses a "weighted average" where pixels closer to the center contribute more to the result.
 * This effectively removes Gaussian noise while preserving edges better than a standard box blur.
 */
class CGaussian : public CNoiseRemoval {
protected:
    /**
     * @brief The standard deviation of the Gaussian distribution.
     * This parameter determines the "spread" or "width" of the bell curve.
     * - A higher sigma value results in a wider curve and stronger blurring.
     * - A lower sigma concentrates the weight on the center pixel (less blur).
     */
    double m_sigma;
public:
    /**
     * @brief Constructor to initialize the Gaussian filter.
     * @param kernel_size The size of the convolution matrix (e.g., 3 for 3x3).
     * @param sigma The standard deviation value.
     */
    CGaussian(int kernel_size, double sigma) : m_sigma(sigma), CNoiseRemoval(kernel_size) {}

    /**
     * @brief Returns the name of the algorithm.
     * @return char* "Noise Removal: Gaussian"
     */
    virtual char* name() override;

    /**
     * @brief Executes the Gaussian smoothing process.
     * * This method:
     * 1. Dynamically generates a 2D Gaussian Kernel based on m_sigma.
     * 2. Normalizes the kernel so the sum of all elements equals 1 (to preserve brightness).
     * 3. Convolves the kernel with the image.
     * @return true If successful.
     */
    virtual bool run() override;
};

#endif