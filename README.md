# Object-Oriented Image Processing Library

![Language](https://img.shields.io/badge/language-C%2B%2B11-blue)
![License](https://img.shields.io/badge/license-MIT-green)

This project is a C++ console application designed to process images using strict **Object-Oriented Programming (OOP)** principles. The system employs a polymorphic architecture to handle different image formats (JPEG, PNG, BMP) and applies various complex image processing algorithms with manual memory management.

## Key Design Principles

This project was built to demonstrate advanced C++ concepts:

* **Abstraction:** Utilizes abstract base classes for Images (`CImage`) and Processors (`CImageProcessing`) to hide implementation details.
* **Polymorphism:** Enables runtime selection of image loaders and processing tools without hard-coding logic.
* **Single Responsibility Principle (SRP):** Strictly separates classes for File I/O (handling formats) and Algorithms (processing pixels).
* **Open/Closed Principle (OCP):** The architecture allows new filters or file formats to be added simply by creating new subclasses, without modifying the existing codebase.

## Supported Formats

The library supports reading and writing the following formats using the `stb_image` backend:

* **JPEG** (`.jpg`, `.jpeg`)
* **PNG** (`.png`)
* **BMP** (`.bmp`)

## Implemented Algorithms

### 1. Edge Detection
* **Sobel Operator:** Calculates the gradient approximation of image intensity.
* **Prewitt Operator:** Discrete differentiation operator for edge detection.
* **Canny Edge Detection:** Multi-stage algorithm to detect a wide range of edges (includes Non-Maximum Suppression).

### 2. Noise Removal
* **Mean Filter:** Smooths images by averaging pixel values.
* **Median Filter:** Effective for removing "salt and pepper" noise.
* **Gaussian Filter:** Reduces image noise and detail using a Gaussian function.

### 3. Image Enhancement
* **Histogram Equalization:** Improves contrast in grayscale images.

---

## Installation & Build

1. **Prerequisites**
* A C++ Compiler (GCC `g++`, Clang, or MSVC)
* Standard C++11 or later.
* Git

2. **Clone the Repository**
Open your terminal and run the following commands to clone the project:

```bash
git clone https://github.com/erdemtoruk/Image-Processing-Library.git
cd Image-Processing-Library
```

3. **Compile**
Run following command to compile:

```bash
g++ src/main.cpp src/CHistogramEqualization.cpp src/CGaussian.cpp \
    src/CMedian.cpp src/CMean.cpp src/CCanny.cpp src/CPrewitt.cpp \
    src/CSobel.cpp src/CImageEnhancement.cpp src/CNoiseRemoval.cpp \
    src/CEdgeDetection.cpp src/CImageProcessing.cpp src/CJpegImage.cpp \
    src/CPngImage.cpp src/CBmpImage.cpp src/CTiffImage.cpp \
    src/stb_implementation.cpp src/CImage.cpp \
    -Iinclude -o main
```

---

## Usage

1. **Prepare Images**
Ensure your input images are located inside the images/ folder in the project root (e.g., images/lenna.jpg).

2. **Run the Application**
```bash
./main
```

3. **Follow the On-Screen Prompts**
Enter the filename (e.g., just type lenna.jpg if it is in the images folder).

Select an algorithm from the menu by entering the corresponding number.

The processed image will be saved automatically with an _out suffix (e.g., lenna_out.jpg) and attempting to open in your default viewer.

---

## Acknowledgments
stb_image: This project uses the stb_image library for low-level image file decoding and encoding.

---

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.