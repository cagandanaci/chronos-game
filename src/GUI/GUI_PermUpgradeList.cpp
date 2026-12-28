#include "GUI_PermUpgradeList.h"

GUI::PermUpgradeList::PermUpgradeList(const TextureManager& textureManager, const std::function<std::vector<PermUpgrade::Data>()>& upgradeGetter, const std::string& name)
	: Component(name), mTextureManager(textureManager), mGetUpgrades(upgradeGetter)
{
}

bool GUI::PermUpgradeList::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::PermUpgradeList::getCollisionBounds() const
{
	return std::nullopt;
}

void GUI::PermUpgradeList::processEvents(const sf::Event& event)
{
}

void GUI::PermUpgradeList::update(sf::Time dt)
{
	mIcons.clear();
	float positionX = 0.f;

	for (const PermUpgrade::Data& upgrade : mGetUpgrades())
	{
		sf::Sprite icon(mTextureManager.get(PermUpgrade::getTextureID(upgrade.type)), PermUpgrade::getIconRect(upgrade.type));

		// The frames have different sizes, so every icon is scaled to the same height.
		const float scale = PERM_UPGRADE_LIST_ICON_HEIGHT / icon.getLocalBounds().size.y;
		icon.setScale({ scale, scale });
		icon.setPosition({ positionX, 0.f });

		positionX += icon.getGlobalBounds().size.x + PERM_UPGRADE_LIST_ICON_SPACING;
		mIcons.push_back(icon);
	}
}

void GUI::PermUpgradeList::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	for (const sf::Sprite& icon : mIcons)
		target.draw(icon, states);
}
