#pragma once

#include "GUI_Component.h"
#include "ResourceManager.h"
#include "Constants.h"

#include <optional>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

namespace GUI
{
	class Container : public Component
	{
	public:
		Container(const std::string& name = DEFAULT_STRING.data());
		virtual ~Container() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		bool hasSelection() const;

		void addToChildren(Component::Ptr component);

		const std::vector<Component::Ptr>& getChildren() const;
		Component::Ptr getChild(size_t index) const;

		void select(size_t index);
		void selectPrevious();
		void selectNext();

		// Returns the index of the child under the given position.
		int getIndexOfChild(const sf::Vector2i position);
		// Updates the selection according to where the cursor is hovering.
		void updateHover(const sf::Vector2i& mousePosition);

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		std::vector<Component::Ptr> mChildren{};
		int mSelectedChild = -1;
	};
}
