#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
namespace toylang::lexing::unicode {
    using rune = uint32_t;
    namespace utf8 {
        class stream
        {
        private:
            std::string_view mSource;
            std::size_t mPosition = 0;

        public:
            explicit stream(std::string_view source)
                : mSource(source)
            {}

            [[nodiscard]]
            bool eof() const noexcept
            {
                return mPosition >= mSource.size();
            }

            [[nodiscard]]
            std::size_t position() const noexcept
            {
                return mPosition;
            }

            [[nodiscard]]
            std::optional<rune> get() noexcept
            {
                if (eof())
                    return std::nullopt;

                return Decode();
            }
            void rewind() noexcept
            {
                mPosition = mLastRuneStart;
            }

        private:
            std::size_t mLastRuneStart = 0;
            [[nodiscard]]
            rune Decode() noexcept
            {
                mLastRuneStart = mPosition;

                const auto first =
                    static_cast<std::uint8_t>(mSource[mPosition++]);
                if (first < 0x80)
                    return first;

                if ((first & 0xE0) == 0xC0)
                {
                    const auto b1 = NextByte();

                    return ((first & 0x1F) << 6)
                         | (b1 & 0x3F);
                }

                if ((first & 0xF0) == 0xE0)
                {
                    const auto b1 = NextByte();
                    const auto b2 = NextByte();

                    return ((first & 0x0F) << 12)
                         | ((b1 & 0x3F) << 6)
                         | (b2 & 0x3F);
                }

                if ((first & 0xF8) == 0xF0)
                {
                    const auto b1 = NextByte();
                    const auto b2 = NextByte();
                    const auto b3 = NextByte();

                    return ((first & 0x07) << 18)
                         | ((b1 & 0x3F) << 12)
                         | ((b2 & 0x3F) << 6)
                         | (b3 & 0x3F);
                }

                return U'\uFFFD';
            }

            [[nodiscard]]
            std::uint8_t NextByte() noexcept
            {
                if (mPosition >= mSource.size())
                    return 0;
                return static_cast<std::uint8_t>(
                    mSource[mPosition++]
                );
            }
        };
    }    
}