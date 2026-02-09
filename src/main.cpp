#include <iostream>
#include <string>
#include <cstdlib>

#include "CImageProcessing.hpp"

#include "CJpegImage.hpp"
#include "CPngImage.hpp"
#include "CBmpImage.hpp"
#include "CTiffImage.hpp"

#include "CSobel.hpp"
#include "CPrewitt.hpp"
#include "CCanny.hpp"

#include "CMean.hpp"
#include "CMedian.hpp"
#include "CGaussian.hpp"
#include "CHistogramEqualization.hpp"

CImage* ImageFactory(const std::string& path) {
    if (path.find(".jpg") != std::string::npos || path.find(".jpeg") != std::string::npos) {
        return new CJpegImage();
    } else if (path.find(".png") != std::string::npos) {
        return new CPngImage();
    } else if (path.find(".bmp") != std::string::npos) {
        return new CBmpImage();
    } else if (path.find(".tif") != std::string::npos || path.find(".tiff") != std::string::npos) {
        return new CTiffImage();
    }
    return nullptr;
}

std::string CreateOutputPath(const std::string& inputPath) {
    std::string outputPath = inputPath;
    size_t dotPos = outputPath.find_last_of('.');
    if (dotPos != std::string::npos) {
        outputPath.insert(dotPos, "_out");
    } else {
        outputPath += "_out";
    }
    return outputPath;
}

void OpenInViewer(const std::string& path) {
    std::string command = "start \"\" \"" + path + "\"";
    system(command.c_str());
}

void ShowMenu() {
    std::cout << "\n--- MENU ---" << std::endl;
    std::cout << "1) Sobel" << std::endl;
    std::cout << "2) Prewitt" << std::endl;
    std::cout << "3) Canny" << std::endl;
    std::cout << "4) Noise Removal: Mean" << std::endl;
    std::cout << "5) Noise Removal: Median" << std::endl;
    std::cout << "6) Noise Removal: Gaussian" << std::endl;
    std::cout << "7) Histogram Equalization" << std::endl;
    std::cout << "E) Exit" << std::endl;
    std::cout << "Choice: ";
}

int main() {
    std::string sInputFile;
    CImage* pCurrentImage = nullptr;
    CImageProcessing* pProcessor = nullptr;

    while (true) {
        std::cout << "Enter input file path (r for same image): ";

        std::string img_file;
        
        if (std::cin.peek() == '\n') {
            std::cin.ignore();
        }
        
        std::getline(std::cin, img_file);

        if(img_file != "r"){
            sInputFile = img_file;
            sInputFile = "images/" + sInputFile;
        }
        
        pCurrentImage = ImageFactory(sInputFile);
        if (pCurrentImage == nullptr) {
            std::cerr << "ERROR: File could not found!" << std::endl;
            continue;
        }

        if (!pCurrentImage->load(sInputFile)) {
            std::cerr << "ERROR: File could not opened!" << std::endl;
            delete pCurrentImage;
            pCurrentImage = nullptr;
            continue;
        }

        std::cout << "Image loaded succesfully: " << pCurrentImage->width() << "x" << pCurrentImage->height() << std::endl;

        char choice;
        ShowMenu();
        std::cin >> choice;

        if (choice == 'E' || choice == 'e') {
            std::cout << "Program ends." << std::endl;
            delete pCurrentImage;
            pCurrentImage = nullptr;
            break;
        }

        int kernel_size;
        pProcessor = nullptr;
        switch (choice) {
            case '1':
                pProcessor = new CSobel();
                break;
            case '2':
                pProcessor = new CPrewitt();
                break;
            case '3':
                pProcessor = new CCanny();
                break;
            case '4':
                std::cout << "Enter kernel size: ";
                std::cin >> kernel_size;
                pProcessor = new CMean(kernel_size);
                break;
            case '5':
                std::cout << "Enter kernel size: ";
                std::cin >> kernel_size;
                pProcessor = new CMedian(kernel_size);
                break;
            case '6':
                std::cout << "Enter kernel size: ";
                std::cin >> kernel_size;
                pProcessor = new CGaussian(kernel_size, 1.0);
                break;
            case '7':
                pProcessor = new CHistogramEqualization();
                break;
            default:
                std::cout << "Invalid Choice!" << std::endl;
                continue;
        }

        if (pProcessor == nullptr) {
            std::cout << "Unexpected Error!" << std::endl;
            continue;
        }

        std::cout << "Using " << pProcessor->name() << std::endl;
        
        pProcessor->setInput(pCurrentImage);
        if(!pProcessor->run()){
            delete pCurrentImage;
            delete pProcessor;
            pCurrentImage = nullptr;
            pProcessor = nullptr;
            continue;
        }
        CImage* pResultImage = pProcessor->getOutput();

        if (pResultImage == nullptr) {
            std::cerr << "ERROR: A problem occurred." << std::endl;
            delete pCurrentImage;
            delete pProcessor;
            pCurrentImage = nullptr;
            pProcessor = nullptr;
            continue;
        }

        std::string sOutputPath = CreateOutputPath(sInputFile);
        
        if(!pResultImage->save(sOutputPath)){
            std::cout << "ERROR: File can not saved" << std::endl;

            delete pCurrentImage;
            pCurrentImage = nullptr;
            delete pProcessor; 
            pProcessor = nullptr;
            continue;
        }
        
        OpenInViewer(sOutputPath);
        std::cout << "Result saved as '" << sOutputPath << "'" << std::endl;

        delete pCurrentImage;
        delete pProcessor;
        pCurrentImage = nullptr;
        pProcessor = nullptr;
    }

    return 0;
}