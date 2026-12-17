#include "QRCodeGenerator.h"
#include "qrcodegen.hpp"

#include <climits>
#include <exception>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

static std::string toSvgString(const qrcodegen::QrCode& qr, int border) {
    if (border < 0)
        throw std::domain_error("Border must be non-negative");
    if (border > INT_MAX / 2 || border * 2 > INT_MAX - qr.getSize())
        throw std::overflow_error("Border too large");

    std::ostringstream sb;
    int size = qr.getSize();
    sb << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    sb << "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">\n";
    sb << "<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" viewBox=\"0 0 "
       << (size + border * 2) << " " << (size + border * 2) << "\" stroke=\"none\">\n";
    sb << "\t<rect width=\"100%\" height=\"100%\" fill=\"#FFFFFF\"/>\n";
    sb << "\t<path d=\"";
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (qr.getModule(x, y)) {
                if (x != 0 || y != 0)
                    sb << " ";
                sb << "M" << (x + border) << "," << (y + border) << "h1v1h-1z";
            }
        }
    }
    sb << "\" fill=\"#000000\"/>\n";
    sb << "</svg>\n";
    return sb.str();
}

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

        file << toSvgString(qr, 4);

        return file.good();
    }
    catch (const std::exception&) {
        return false;
    }
}
