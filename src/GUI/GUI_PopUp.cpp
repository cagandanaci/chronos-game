#include "GUI_PopUp.h"
#include "Input.h"
#include "SoundPlayer.h"

#include <array>

GUI::PopUp::PopUp(const sf::Texture& texture, const sf::IntRect& panelRect, const std::string& name)
	: Container(name), mTexture(texture)
{
	buildPanel(panelRect);
}

GUI::PopUp::PopUp(const TextureManager& textureManager, const std::string& name)
	: PopUp(textureManager.get(TextureID::PopUpPanels), DEFAULT_POPUP_PANEL_RECT, name)
{}

void GUI::PopUp::setScale(float scale)
{
	Container::setScale({ scale, scale });
}

void GUI::PopUp::close()
{
	mClosed = true;
}

bool GUI::PopUp::isClosed() const
{
	return mClosed;
}

void GUI::PopUp::update(sf::Time dt)
{
	if (Input::isJustPressed(Input::ID::Cancel))
	{
		SoundPlayer::play(SoundID::Cancel, 10.f);
		close();
		return;
	}

	Container::update(dt);
}

void GUI::PopUp::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	sf::RenderStates panelStates = states;
	panelStates.transform *= getTransform();
	panelStates.texture = &mTexture;
	target.draw(mPanel, panelStates);

	Container::draw(target, states);
}

void GUI::PopUp::buildPanel(const sf::IntRect& panelRect)
{
	const sf::FloatRect source(panelRect);
	const sf::Vector2f sourceEnd = source.position + source.size;
	const sf::Vector2f end = POPUP_SIZE / 2.f;
	const float border = POPUP_PIECE_SIZE * POPUP_PANEL_SCALE;

	// The edges of the pieces, on the texture and on the pop-up. The corners keep their size, the rest fills the space between them.
	const std::array<float, 4> sourceX{ source.position.x, source.position.x + POPUP_PIECE_SIZE, sourceEnd.x - POPUP_PIECE_SIZE, sourceEnd.x };
	const std::array<float, 4> sourceY{ source.position.y, source.position.y + POPUP_PIECE_SIZE, sourceEnd.y - POPUP_PIECE_SIZE, sourceEnd.y };
	const std::array<float, 4> panelX{ -end.x, -end.x + border, end.x - border, end.x };
	const std::array<float, 4> panelY{ -end.y, -end.y + border, end.y - border, end.y };

	for (std::size_t row = 0; row < 3; ++row)
	{
		for (std::size_t column = 0; column < 3; ++column)
		{
			const auto corner = [&](std::size_t x, std::size_t y)
			{
				return sf::Vertex{ { panelX[x], panelY[y] }, sf::Color::White, { sourceX[x], sourceY[y] } };
			};

			const sf::Vertex topLeft = corner(column, row);
			const sf::Vertex topRight = corner(column + 1, row);
			const sf::Vertex bottomLeft = corner(column, row + 1);
			const sf::Vertex bottomRight = corner(column + 1, row + 1);

			for (const sf::Vertex& vertex : { topLeft, topRight, bottomLeft, bottomLeft, topRight, bottomRight })
				mPanel.append(vertex);
		}
	}
}
