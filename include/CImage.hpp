#ifndef CIMAGE_HPP
#define CIMAGE_HPP

#include <iostream>

/**
 * @brief Abstract Base Class for image data management.
 * This class serves as the root of the polymorphic image hierarchy.
 * It encapsulates the raw pixel data and dimensions.
 * The pixel data is stored as a flat 1D array of unsigned chars.
 */
class CImage {
protected:
    int m_w;    ///< Width of the image in pixels.
    int m_h;    ///< Height of the image in pixels.
    int m_c;    ///< Number of channels.

    unsigned char* m_buf;   ///< Raw pointer to the pixel data.
public:
    /**
     * @brief Default Constructor. Initializes dimensions to 0 and buffer to nullptr.
     */
    CImage();

    /**
     * @brief Virtual Destructor.
     * Ensures that the derived class destructors are called when 
     * deleting a CImage pointer. This prevents memory leaks by correctly 
     * freeing the specific resources of JPEG/PNG/BMP classes.
     */
    virtual ~CImage();

    /**
     * @brief Pure virtual function to load an image from the disk.
     * @param path File path of the image.
     * @return true if successful, false otherwise.
     */
    virtual bool load(std::string path) = 0;

    /**
     * @brief Pure virtual function to save the current image to the disk.
     * @param path Destination file path.
     * @return true if successful, false otherwise.
     */
    virtual bool save(std::string path) = 0;

    /**
     * @brief Factory method to create an empty instance of the same derived type.
     * Useful for algorithms that need to create an output image of the same format
     * as the input image, without knowing the specific type at compile time.
     */
    virtual CImage* create_empty() = 0;

    // Getters
    int width();            ///< Returns image width.
    int height();           ///< Returns image height.
    int channels();         ///< Returns number of color channels.
    unsigned char* data();  ///< Returns direct pointer to raw pixel data.

    /**
     * @brief Allocates raw memory for the pixel buffer.
     * This function handles the low-level memory allocation
     * based on the requested dimensions (w * h * c).
     * @return true if memory allocation is successful.
     */
    bool alloc(int w, int h, int c);

    /**
     * @brief Releases the memory allocated for the pixel buffer.
     * Safe to call multiple times.
     */
    void freebuf();
};

#endif