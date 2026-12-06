#pragma once

namespace GUI
{
	class Component : public sf::Drawable, public sf::Transformable
	{
	public:
		using Ptr = std::shared_ptr<Component>;

		Component() = default;
		virtual ~Component() = default;
		
		// GUI::Components can't be copied.
		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		// Returns true if componenet is selectable.
		virtual bool isSelectable() const = 0;
		// Returns collision bounds for the components that can be used if mouse is being hovered on component, or std::nullopt.
		virtual std::optional<sf::FloatRect> getCollisionBounds() const = 0;

		bool isSelected() const;
		virtual void select();
		virtual void deselect();

		virtual bool isActive() const;
		virtual void activate();
		virtual void deactivate();

		virtual void processEvents(const std::optional<sf::Event> event) = 0;
		virtual void update(sf::Time dt) = 0;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		bool mIsSelected = false;
		bool mIsActive = false;
	};
}
