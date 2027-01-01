#include "samp_version_manager.hpp"
#include "system/logger.hpp"

namespace
{
    struct KnownSampBuild
    {
        DWORD timestamp;
        DWORD sizeOfImage;
        SampVersion version;
    };

    constexpr KnownSampBuild kKnownSampBuilds[] = {
        { 0x5542F47A, 0x330000, SampVersion::V037R1 },
        { 0x59C30C94, 0x335000, SampVersion::V037R2 },
        // R3 and R3-1 both report file version 0.3.7.2; keep their PE signatures distinct.
        { 0x5C08E5BC, 0x27E000, SampVersion::V037R3 },
        { 0x5C0B4243, 0x27E000, SampVersion::V037R3_1 },
        { 0x5DD606CD, 0x27E000, SampVersion::V037R4 },
        { 0x6372C39E, 0x27E000, SampVersion::V037R5 },
        { 0x5A6A3130, 0x2BE000, SampVersion::V03DLR1 },
    };

    SampVersion DetectByPeHeader(HMODULE module, DWORD& timestamp, DWORD& sizeOfImage)
    {
        const auto* base = reinterpret_cast<const BYTE*>(module);
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE)
            return SampVersion::Unknown;

        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
        if (nt->Signature != IMAGE_NT_SIGNATURE)
            return SampVersion::Unknown;

        timestamp = nt->FileHeader.TimeDateStamp;
        sizeOfImage = nt->OptionalHeader.SizeOfImage;

        for (const auto& build : kKnownSampBuilds)
        {
            if (build.timestamp == timestamp && build.sizeOfImage == sizeOfImage)
                return build.version;
        }

        return SampVersion::Unknown;
    }
}

bool SampVersionManager::Initialize()
{
    while ((_sampModule = ::GetModuleHandleA("samp.dll")) == nullptr)
        ::Sleep(100);

    if (!_sampModule)
    {
        LOG_ERROR("samp.dll module handle is null.");
        _version = SampVersion::Unknown;
        return false;
    }

    DWORD timestamp = 0;
    DWORD sizeOfImage = 0;
    _version = DetectByPeHeader(_sampModule, timestamp, sizeOfImage);
    if (_version == SampVersion::Unknown)
    {
        LOG_ERROR("Unsupported SA-MP client (timestamp=0x{:08X}, size=0x{:X}).", timestamp, sizeOfImage);
        return false;
    }

    LOG_INFO("Detected SA-MP version : {} (PE signature)", GetVersionString());
    return true;
}

const char* SampVersionManager::GetVersionString() const
{
    switch (_version)
    {
        case SampVersion::V037R1:
            return "0.3.7-R1";
        case SampVersion::V037R2:
            return "0.3.7-R2";
        case SampVersion::V037R3:
            return "0.3.7-R3";
        case SampVersion::V037R3_1:
            return "0.3.7-R3-1";
        case SampVersion::V037R4:
            return "0.3.7-R4";
        case SampVersion::V037R5:
            return "0.3.7-R5-1";
        case SampVersion::V03DLR1:
            return "0.3.DL-R1";
        default:
            return "Unknown";
    }
}
