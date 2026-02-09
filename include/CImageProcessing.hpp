#ifndef CIMAGEPROCESSING_HPP
#define CIMAGEPROCESSING_HPP

#include "CImage.hpp"

/**
 * @brief Abstract Base Class for all image processing algorithms.
 * This class defines the unified interface that every 
 * algorithm must implement. It allows the main application to use different 
 * algorithms interchangeably without knowing their specific types.
 */
class CImageProcessing {
protected:
    /**
     * @brief Pointer to the source image.
     * The algorithm reads from this image but should strictly NOT modify it
     */
    CImage* m_in;

    /**
     * @brief Pointer to the destination (result) image.
     * The algorithm allocates memory for this image and writes the processing results here.
     */
    CImage* m_out;

public:
    /**
     * @brief Default Constructor.
     * Initializes input and output pointers to nullptr.
     */
    CImageProcessing();

    /**
     * @brief Virtual Destructor.
     * Ensures derived classes are properly destroyed.
     * Also handles the cleanup of the m_out image if it hasn't been transferred to the caller.
     */
    virtual ~CImageProcessing();

    /**
     * @brief Sets the target image to be processed.
     * @param in Pointer to the loaded CImage object.
     */
    void setInput(CImage* in);

    /**
     * @brief Retrieves the result of the processing.
     * @return CImage* Pointer to the processed image.
     * Warning: The caller usually takes ownership of this pointer after retrieval.
     */
    CImage* getOutput();

    /**
     * @brief Pure virtual function to identify the algorithm.
     * Each derived class must implement this to return its specific name
     * Used for UI/Logging.
     * @return char* The string name of the algorithm.
     */
    virtual char* name() = 0;

    /**
     * @brief Pure virtual function to execute the algorithm.
     * This is the entry point for the actual image processing logic.
     * Derived classes must implement their specific mathematical operations here.
     * @return true If the process completes successfully.
     * @return false If input is missing or an error occurs.
     */
    virtual bool run() = 0;
};

#endif