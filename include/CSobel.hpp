#ifndef CSOBEL_HPP
#define CSOBEL_HPP

#include "CEdgeDetection.hpp"

/**
 * @brief Concrete implementation of the Sobel Operator for edge detection.
 * Computes the approximate gradient magnitude of the image intensity function.
 */
class CSobel : public CEdgeDetection{
public:
    /**
     * @brief Returns the algorithm name "Sobel Algorithm".
     */
    virtual char* name() override;

    /**
     * @brief Executes the Sobel edge detection algorithm.
     * @return true if successful.
     */
    virtual bool run() override;
};

#endif