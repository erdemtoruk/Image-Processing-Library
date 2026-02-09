#ifndef CBMPIMAGE_HPP
#define CBMPIMAGE_HPP

#include "CImage.hpp"

/**
 * @brief Concrete implementation of CImage for handling BMP files.
 *  This class provides specific implementations for loading and saving
 * images in the uncompressed BMP format.
 */
class CBmpImage : public CImage {
public:
    /**
     * @brief Loads image data from a BMP file at the specified path.
     * @param path The full file path to the .bmp image.
     * @return true If the image is loaded successfully.
     * @return false If the file cannot be found or the format is invalid.
     */
    virtual bool load(std::string path) override;

    /**
     * @brief Saves the current pixel data to the disk as a BMP file.
     * @param path The destination path where the image will be saved.
     * @return true If the file is successfully written.
     * @return false If a write error occurs.
     */
    virtual bool save(std::string path) override;

    /**
     * @brief Factory method to create a new, empty instance of CBmpImage.
     * This is useful for polymorphic operations where a fresh object 
     * of the specific derived type is needed.
     * @return CImage* A pointer to the new CBmpImage object.
     */
    virtual CImage* create_empty() override;
};

#endif