#include "GUI_TempUpgradeList.h"

GUI::TempUpgradeList::TempUpgradeList(const sf::Font& font, const std::function<std::vector<TempUpgrade::Data>()>& upgradeGetter, const std::string& name)
	: Component(name), mFont(font), mGetUpgrades(upgradeGetter)
{
}

bool GUI::TempUpgradeList::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::TempUpgradeList::getCollisionBounds() const
{
	return std::nullopt;
}

void GUI::TempUpgradeList::processEvents(const sf::Event& event)
{
}

void GUI::TempUpgradeList::update(sf::Time dt)
{
	mTexts.clear();

	for (const TempUpgrade::Data& upgrade : mGetUpgrades())
	{
		sf::Text text(mFont, TempUpgrade::getName(upgrade.type), TEMP_UPGRADE_LIST_TEXT_SIZE);
		text.setFillColor(TempUpgrade::getColor(upgrade.type));
		text.setOutlineColor(sf::Color::Black);
		text.setOutlineThickness(1.f);
		text.setPosition({ 0.f, mTexts.size() * TEMP_UPGRADE_LIST_LINE_HEIGHT });

		mTexts.push_back(text);
	}
}

void GUI::TempUpgradeList::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	for (const sf::Text& text : mTexts)
		target.draw(text, states);
}
