#pragma once

// Simple linear RGB color in [0,1] used by all effect composition.
struct Rgb
{
	float r{ 0.0f };
	float g{ 0.0f };
	float b{ 0.0f };

	constexpr Rgb() = default;
	constexpr Rgb(float a_r, float a_g, float a_b) : r(a_r), g(a_g), b(a_b) {}

	static constexpr Rgb FromHex(std::uint32_t a_rgb)
	{
		return { ((a_rgb >> 16) & 0xFF) / 255.0f, ((a_rgb >> 8) & 0xFF) / 255.0f, (a_rgb & 0xFF) / 255.0f };
	}

	constexpr Rgb operator*(float a_s) const { return { r * a_s, g * a_s, b * a_s }; }
	constexpr Rgb operator+(const Rgb& o) const { return { r + o.r, g + o.g, b + o.b }; }

	[[nodiscard]] Rgb Clamped() const
	{
		return { std::clamp(r, 0.0f, 1.0f), std::clamp(g, 0.0f, 1.0f), std::clamp(b, 0.0f, 1.0f) };
	}

	// Razer COLORREF layout: 0x00BBGGRR
	[[nodiscard]] std::uint32_t ToColorRef(float a_brightness = 1.0f) const
	{
		const auto c = (*this * a_brightness).Clamped();
		const auto R = static_cast<std::uint32_t>(c.r * 255.0f + 0.5f);
		const auto G = static_cast<std::uint32_t>(c.g * 255.0f + 0.5f);
		const auto B = static_cast<std::uint32_t>(c.b * 255.0f + 0.5f);
		return R | (G << 8) | (B << 16);
	}
};

inline Rgb Lerp(const Rgb& a, const Rgb& b, float t)
{
	t = std::clamp(t, 0.0f, 1.0f);
	return { a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t };
}

// Screen blend: brightens, good for flashes/glows on top of a base layer.
inline Rgb Screen(const Rgb& a, const Rgb& b, float t)
{
	const Rgb s{ 1.0f - (1.0f - a.r) * (1.0f - b.r), 1.0f - (1.0f - a.g) * (1.0f - b.g), 1.0f - (1.0f - a.b) * (1.0f - b.b) };
	return Lerp(a, s, t);
}

namespace Palette
{
	inline constexpr Rgb Black{ 0.0f, 0.0f, 0.0f };
	inline constexpr Rgb White{ 1.0f, 1.0f, 1.0f };
	inline constexpr Rgb Health = Rgb::FromHex(0xD01010);
	inline constexpr Rgb Magicka = Rgb::FromHex(0x1050FF);
	inline constexpr Rgb Stamina = Rgb::FromHex(0x20D040);
	inline constexpr Rgb Frost = Rgb::FromHex(0x9FE8FF);
	inline constexpr Rgb Gold = Rgb::FromHex(0xFFB020);
	inline constexpr Rgb Ember = Rgb::FromHex(0xFF5A10);
	inline constexpr Rgb Torch = Rgb::FromHex(0xFF8C30);
	inline constexpr Rgb Night = Rgb::FromHex(0x0A1440);
	inline constexpr Rgb Dawn = Rgb::FromHex(0xFF7040);
	inline constexpr Rgb Day = Rgb::FromHex(0x80C0FF);
	inline constexpr Rgb Rain = Rgb::FromHex(0x3050A0);
	inline constexpr Rgb Snow = Rgb::FromHex(0xC8E0FF);
	inline constexpr Rgb Cloud = Rgb::FromHex(0x606878);
	inline constexpr Rgb Water = Rgb::FromHex(0x0070C0);
	inline constexpr Rgb Sneak = Rgb::FromHex(0x40108A);
	inline constexpr Rgb Vampire = Rgb::FromHex(0x8A0020);
	inline constexpr Rgb Werewolf = Rgb::FromHex(0xB06010);
	inline constexpr Rgb Hunger = Rgb::FromHex(0xFF9020);
	inline constexpr Rgb Thirst = Rgb::FromHex(0x20A0FF);
	inline constexpr Rgb Fatigue = Rgb::FromHex(0xA060FF);
	inline constexpr Rgb Shout = Rgb::FromHex(0xFFD060);
}
