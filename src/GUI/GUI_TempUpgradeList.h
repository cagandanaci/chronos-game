#pragma once

#include "GUI_Component.h"
#include "Upgrade.h"
#include "Constants.h"

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

namespace GUI
{
	// Lists the names of the temporary upgrades and the seconds they have left from top to bottom, in the color of their orbs.
	class TempUpgradeList : public Component
	{
	public:
		TempUpgradeList(const sf::Font& font, const std::function<std::vector<TempUpgrade::Data>()>& upgradeGetter, const std::string& name = DEFAULT_STRING.data());
		virtual ~TempUpgradeList() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		const sf::Font& mFont;
		std::function<std::vector<TempUpgrade::Data>()> mGetUpgrades;

		std::vector<sf::Text> mTexts;
	};
}
