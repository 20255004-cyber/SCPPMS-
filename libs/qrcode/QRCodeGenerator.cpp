#include "QRCodeGenerator.h"
#include "qrcodegen.hpp"

#include <fstream>
#include <exception>

bool QRCodeGenerator::saveSvg(
    const std::string& text,
    const std::string& filePath
) {
    try {
        qrcodegen::QrCode qr =
            qrcodegen::QrCode::encodeText(
                text.c_str(),
                qrcodegen::QrCode::Ecc::MEDIUM
            );

        std::ofstream file(filePath);

        if (!file.is_open())
            return false;

        file << qr.toSvgString(4);

        return file.good();
    }
    catch (const std::exception&) {
        return false;
    }
}
