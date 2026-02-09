#ifndef CCANNY_HPP
#define CCANNY_HPP
#define M_PI 3.14159265358979323846

#include "CEdgeDetection.hpp"

/**
 * @brief Concrete implementation of the Canny Edge Detection algorithm.
 * The Canny algorithm is a multi-stage edge detector that is known as the "optimal detector".
 * It involves:
 * 1. Noise reduction.
 * 2. Gradient calculation.
 * 3. Non-maximum suppression.
 * 4. Hysteresis thresholding.
 */
class CCanny : public CEdgeDetection{
public:
    /**
     * @brief Returns the string identifier of this algorithm.
     * @return char* Always returns the string literal "Canny Algorithm".
     */
    virtual char* name() override;

    /**
     * @brief Executes the full Canny Edge Detection pipeline on the current image.
     * This function orchestrates the internal steps: smoothing, gradient computation,
     * non-max suppression, and hysteresis to produce the final binary edge map.
     * @return true If the algorithm completes successfully.
     * @return false If there is no input image or an error occurs during processing.
     */
    virtual bool run() override;
};

#endif