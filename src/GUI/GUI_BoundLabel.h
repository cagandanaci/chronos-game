#pragma once

#include "GUI_Label.h"
#include "Constants.h"

#include <functional>
#include <string>

#include <SFML/Graphics.hpp>

namespace GUI
{
	// A label that gets its text from a function in every update. Text set with setText is overwritten.
	class BoundLabel : public Label
	{
	public:
		BoundLabel(const sf::Font& font, const std::function<std::string()>& textGetter, const std::string& name = DEFAULT_STRING.data(), LabelPreset preset = LabelPreset::Default);
		virtual ~BoundLabel() = default;

		void update(sf::Time dt) override;

	private:
		std::function<std::string()> mGetText;
	};
}
