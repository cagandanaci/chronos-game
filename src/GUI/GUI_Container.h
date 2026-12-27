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

		// The first selectable child added gets selected.
		void addToChildren(Component::Ptr component);

		const std::vector<Component::Ptr>& getChildren() const;
		Component::Ptr getChild(size_t index) const;

		void select(size_t index);
		// Selects the first selectable child, if there is one.
		void selectFirst();
		// Both select the first selectable child if nothing is selected.
		void selectPrevious();
		void selectNext();

		// Returns the index of the child under the given position.
		int getIndexOfChild(const sf::Vector2i position);
		// Selects the child the cursor is hovering over, and deselects it when the cursor leaves it.
		void updateHover(const sf::Vector2i& mousePosition);

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		// Changes the selection and activates the selected child with the keyboard or the joystick.
		void processRealTimeInput();
		// Activates the child, or deactivates it if it's already active.
		void toggleChild(size_t index);

		std::vector<Component::Ptr> mChildren{};
		int mSelectedChild = -1;

		// False after the keyboard or the joystick changes the selection, until the mouse leaves MOUSE_DEADZONE.
		bool mMouseActive = true;
		// The last position of the mouse while it was active.
		sf::Vector2i mLastActiveMousePosition;
		// True until the first update, so the press that opened a menu doesn't also activate a button in it.
		bool mIgnoreRealTimeInput = true;
	};
}
