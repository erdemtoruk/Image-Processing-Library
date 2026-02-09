#ifndef CPREWITT_HPP
#define CPREWITT_HPP

#include "CEdgeDetection.hpp"

/**
 * @brief Concrete implementation of the Prewitt Operator for edge detection.
 * Computes the gradient of image intensity using discrete differentiation.
 */
class CPrewitt : public CEdgeDetection{
public:
    /**
     * @brief Returns the algorithm name "Prewitt Algorithm".
     */
    virtual char* name() override;

    /**
     * @brief Executes the Prewitt edge detection algorithm.
     * @return true if successful.
     */
    virtual bool run() override;
};

#endif