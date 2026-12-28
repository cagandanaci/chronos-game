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
	// Shows the icons of the permanent upgrades from left to right.
	class PermUpgradeList : public Component
	{
	public:
		PermUpgradeList(const TextureManager& textureManager, const std::function<std::vector<PermUpgrade::Data>()>& upgradeGetter, const std::string& name = DEFAULT_STRING.data());
		virtual ~PermUpgradeList() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		const TextureManager& mTextureManager;
		std::function<std::vector<PermUpgrade::Data>()> mGetUpgrades;

		std::vector<sf::Sprite> mIcons;
	};
}
