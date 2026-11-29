// SenseText.h - turns SCSI sense data / opcodes into readable text for errors and the burn log.
#pragma once
#include <cstdint>
#include <string>

namespace dis {

// e.g. "Illegal request: invalid field in parameter list (05/26/00)"
std::string senseDescription(uint8_t key, uint8_t asc, uint8_t ascq);
const char* mmcOpcodeName(uint8_t opcode);

// MMC "current profile" (from GET CONFIGURATION) as a name: 0x0009 -> "CD-R", 0x0010 -> "DVD-ROM".
const char* mediaProfileName(uint16_t profile);

// True for the profiles this writer can burn: CD-R, CD-RW and high-speed CD-RW.
bool isCdRecordableProfile(uint16_t profile);

} // namespace dis
