#pragma once

#include <memory>
#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

namespace GUI
{
	class Component : public sf::Drawable, public sf::Transformable
	{
	public:
		using Ptr = std::shared_ptr<Component>;

		Component(const std::string& name);
		virtual ~Component() = default;
		
		// GUI::Components can't be copied.
		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		// Returns true if the component is selectable.
		virtual bool isSelectable() const = 0;
		// Returns the collision bounds used to check whether the mouse is hovering over the component, or std::nullopt.
		virtual std::optional<sf::FloatRect> getCollisionBounds() const = 0;

		unsigned int getID() const;

		bool isSelected() const;
		virtual void select();
		virtual void deselect();

		virtual bool isActive() const;
		virtual void activate();
		virtual void deactivate();

		virtual void processEvents(const sf::Event& event) = 0;
		virtual void update(sf::Time dt) = 0;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

		std::string name;
	private:
		const unsigned int mID;

		bool mIsSelected = false;
		bool mIsActive = false;
	};
}
