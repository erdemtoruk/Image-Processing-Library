#ifndef CMEDIAN_HPP
#define CMEDIAN_HPP

#include "CNoiseRemoval.hpp"

/**
 * @brief Concrete implementation of the Median Filter.
 * It replaces each pixel with the median value of its neighboring pixels.
 */
class CMedian : public CNoiseRemoval {
public:
    /**
     * @brief Constructor to initialize the Median filter.
     * @param kernel_size The size of the window (e.g., 3 for 3x3).
     * Must be an odd number to have a central pixel.
     */
    CMedian(int kernel_size) : CNoiseRemoval(kernel_size) {}

    /**
     * @brief Returns the name of the algorithm.
     * @return char* "Noise Removal: Median"
     */
    virtual char* name() override;

    /**
     * @brief Executes the Median filtering process.
     * The algorithm performs the following for each pixel window:
     * Collects the intensity values of all pixels in the kernel.
     * Sorts these values in ascending order.
     * Selects the median as the new pixel value.
     * @return true If the operation completes successfully.
     */
    virtual bool run() override;
};

#endif