#ifndef CMEAN_HPP
#define CMEAN_HPP

#include "CNoiseRemoval.hpp"

/**
 * @brief Concrete implementation of the Mean Filter.
 * This linear filter smoothes the image by replacing each pixel with the
 * average value of its neighbors.
 */
class CMean : public CNoiseRemoval {
public:
    /**
     * @brief Constructor to initialize the Mean filter.
     * @param kernel_size The dimension of the square window.
     * Larger kernels produce stronger blurring effects.
     */
    CMean(int kernel_size) : CNoiseRemoval(kernel_size) {}

    /**
     * @brief Returns the name of the algorithm.
     * @return char* "Noise Removal: Mean"
     */
    virtual char* name() override;

    /**
     * @brief Executes the Mean filtering process.
     * The algorithm iterates through every pixel, sums the
     * values of pixels within the kernel_size window,
     * and divides by the total number of pixels.
     * @return true If the smoothing operation is successful.
     */
    virtual bool run() override;
};

#endif