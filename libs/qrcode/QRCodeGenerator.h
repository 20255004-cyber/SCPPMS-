#ifndef QRCODEGENERATOR_H
#define QRCODEGENERATOR_H

#include <string>

class QRCodeGenerator {
public:
    static bool saveSvg(const std::string& text, const std::string& filePath);
};

#endif
