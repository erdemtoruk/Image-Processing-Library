#ifndef CPNGIMAGE_HPP
#define CPNGIMAGE_HPP

#include "CImage.hpp"

/**
 * @brief Concrete implementation of CImage for handling PNG files.
 * This class manages the loading and saving of .png images.
 */
class CPngImage : public CImage {
public:
    /**
     * @brief Loads image data from a PNG file at the specified path.
     * @param path The full file path to the .png image.
     * @return true If the image is loaded successfully.
     * @return false If the file cannot be found or the format is invalid.
     */
    virtual bool load(std::string path) override;

    /**
     * @brief Saves the current pixel data to the disk as a PNG file.
     * @param path The destination path where the image will be saved.
     * @return true If the file is successfully written.
     * @return false If a write error occurs.
     */
    virtual bool save(std::string path) override;

    /**
     * @brief Factory method to create a new, empty instance of CPngImage.
     * This is useful for polymorphic operations where a fresh object 
     * of the specific derived type is needed.
     * @return CImage* A pointer to the new CPngImage object.
     */
    virtual CImage* create_empty() override; 
};

#endif