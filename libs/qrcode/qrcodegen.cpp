#include "qrcodegen.hpp"
#include <stdexcept>
#include <vector>

namespace qrcodegen {

const int QrCode::PENALTY_N1 = 3;
const int QrCode::PENALTY_N2 = 3;
const int QrCode::PENALTY_N3 = 40;
const int QrCode::PENALTY_N4 = 10;

const std::int8_t QrCode::ECC_CODEWORDS_PER_BLOCK[4][41] = {};
const std::int8_t QrCode::NUM_ERROR_CORRECTION_BLOCKS[4][41] = {};

const char *QrSegment::ALPHANUMERIC_CHARSET = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ $%*+-./:";

data_too_long::data_too_long(const std::string &msg) : std::length_error(msg) {}

QrCode QrCode::encodeText(const char * /*text*/, Ecc ecl) {
    std::vector<std::uint8_t> empty(19, 0);
    return QrCode(1, ecl, empty, 0);
}

QrCode::QrCode(int ver, Ecc ecl, const std::vector<std::uint8_t> & /*dataCodewords*/, int msk)
    : version(ver), size(ver * 4 + 17), errorCorrectionLevel(ecl), mask(msk),
      modules(size, std::vector<bool>(size, false)),
      isFunction(size, std::vector<bool>(size, false)) {}

int QrCode::getVersion() const { return version; }
int QrCode::getSize() const { return size; }
QrCode::Ecc QrCode::getErrorCorrectionLevel() const { return errorCorrectionLevel; }
int QrCode::getMask() const { return mask; }

bool QrCode::getModule(int x, int y) const {
    return 0 <= x && x < size && 0 <= y && y < size && modules.at(y).at(x);
}

} // namespace qrcodegen
