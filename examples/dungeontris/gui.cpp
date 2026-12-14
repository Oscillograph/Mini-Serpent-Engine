#include "mse/utils/logger.h"
#include <utf8/cpp17.h>
#include <mse/systems/windows/window.h>
#include <mse/systems/windows/window_manager.h>
#include <mse/systems/windows/layers/layer.h>
#include <mse/systems/resources/resource_manager.h>
#include <mse/systems/platform/renderer/texture.h>
#include <mse/systems/platform/rendererAPI.h>
#include <mse/systems/platform/renderer_base.h>
#include <mse/systems/platform/audio/soundman.h>
#include <dungeontris/gui.h>
#include <dungeontris/game-fwd.h>

#include <sstream>

extern DTetris::GameDB gameDB;
extern DTetris::Game game;

namespace mse
{
	namespace gui
	{
		// general initialization
		StoreItem::StoreItem()
		{
		}

		StoreItem::StoreItem(Layer* layer, const glm::uvec4& area, const glm::uvec4& image, int cost)
		{
			Init(layer, area, image, cost);
		}

		void StoreItem::Init(Layer* layer, const glm::uvec4& area, const glm::uvec4& image, int cost)
		{
			// model
			parentLayer = layer;
			windowUser = layer->GetWindow();
			m_elementName = "StoreItem";
			layerArea = area;

			ChangeCost(cost);

			layerMask.resize(area.z * area.w);
			for (unsigned int x = 0; x < area.z; ++x)
			{
				for (unsigned int y = 0; y < area.w; ++y)
				{
					layerMask[x + y*area.z] = id;
				}
			}

			// view
			if (layer != nullptr)
			{
				m_spriteList = ResourceManager::UseTexture("./data/img/screen-images.png", windowUser, {0, 0, 0});
				m_imageSource = image;
				m_font = mse::ResourceManager::UseResource(mse::ResourceType::FontBitmap, "./data/fonts/my8bit2.bmp", parentLayer->GetWindow());
				m_costTexture = ResourceManager::CreateTexture(
					parentLayer->GetWindow(),
					parentLayer->GetWindow()->GetRenderer()->GetActiveRenderer(),
					40,
					11);
				Renderer::SurfaceDrawText(
					(Texture*)m_costTexture->data,
					{15, 2, 25, 11},
					1,
					m_text,
					m_font,
					{0, 0, 0, 255});
				((Texture*)(m_costTexture->data))->Update();

				SetupTexture();
			}

			// controller
			// setup interaction
			callbacks[EventTypes::GUIItemMouseButtonDown] = [&](SDL_Event* event){
				//				MSE_CORE_LOG(m_elementName, ": ...");
				SoundMan::PlaySound("data/audio/sounds/click.wav");
			};

			callbacks[EventTypes::GUIItemMouseButtonUp] = [&](SDL_Event* event){
				//				MSE_CORE_LOG(m_elementName, ": Yay, you clicked me!");
			};

			callbacks[EventTypes::GUIItemMouseOver] = [&](SDL_Event* event){
				//				MSE_CORE_LOG(m_elementName, ": Hello, Mouse!");
			};

			callbacks[EventTypes::GUIItemMouseOut] = [&](SDL_Event* event){
				//				MSE_CORE_LOG(m_elementName, ": Goodbye, Mouse!");
			};
		}

		StoreItem::~StoreItem()
		{
			if (m_costTexture != nullptr)
			{
				ResourceManager::DropResource(m_costTexture, windowUser);
			}

			if (m_font != nullptr)
			{
				ResourceManager::DropResource(m_font, windowUser);
			}

			if (m_texture != nullptr)
			{
				ResourceManager::DropResource(m_texture, windowUser);
				MSE_CORE_LOG("StoreItem: texture dropped");
			}
		}

		// general GUIItem interface
		void StoreItem::Display()
		{
			glm::vec4 scaled = {
				(float)layerArea.x / WindowManager::GetCurrentWindow()->GetPrefs().width,
				(float)layerArea.y / WindowManager::GetCurrentWindow()->GetPrefs().height,
				(float)layerArea.z / WindowManager::GetCurrentWindow()->GetPrefs().width,
				(float)layerArea.w / WindowManager::GetCurrentWindow()->GetPrefs().height,
			};

			SDL_FRect destRect = {
				(float)layerArea.x / WindowManager::GetCurrentWindow()->GetPrefs().width,
				(float)layerArea.y / WindowManager::GetCurrentWindow()->GetPrefs().height,
				(float)layerArea.z / WindowManager::GetCurrentWindow()->GetPrefs().width,
				(float)layerArea.w / WindowManager::GetCurrentWindow()->GetPrefs().height,
			};

			// item icon
			SDL_Rect srcRect;
			if (!(state & StoreItemStates::Disabled))
			{
				if (!(state & StoreItemStates::Hover) && !(state & StoreItemStates::Pressed))
				{
					srcRect = {
						0, 0, layerArea.z, layerArea.w
					};
				} else {
					if (state & StoreItemStates::Hover)
					{
						srcRect = {
							layerArea.z, 0, layerArea.z, layerArea.w
						};
					}

					if (state & StoreItemStates::Pressed)
					{
						srcRect = {
							layerArea.z * 2, 0, layerArea.z, layerArea.w
						};
					}
				}
			} else {
				srcRect = {
					layerArea.z * 3, 0, layerArea.z, layerArea.w
				};
			}

			Renderer::DrawTexture((Texture*)(m_texture->data), &destRect, &srcRect);

			// buy/equip button
			if (state & StoreItemStates::Bought)
			{
				// always show when equipped
				if (state & StoreItemStates::Equipped)
				{
					if (state & StoreItemStates::Pressed)
					{
						srcRect = {560, 29, 40, 11};
					} else {
						srcRect = {520, 29, 40, 11};
					}
				} else {
					// show only when hovered/pressed
					if ((state & StoreItemStates::Hover) ||
						(state & StoreItemStates::Pressed))
					{
						if (state & StoreItemStates::Hover)
						{
							srcRect = {480, 29, 40, 11};
						}

						if (state & StoreItemStates::Pressed)
						{
							srcRect = {560, 29, 40, 11};
						}
					} else {
						srcRect = {0, 0, 0, 0};
					}
				}
			} else {
				srcRect = {440, 29, 40, 11};
			}

			destRect = {
				(float)layerArea.x 		  / WindowManager::GetCurrentWindow()->GetPrefs().width,
				(float)(layerArea.y + 16) / WindowManager::GetCurrentWindow()->GetPrefs().height,
				(float)layerArea.z 		  / WindowManager::GetCurrentWindow()->GetPrefs().width,
				(float)(layerArea.w - 16) / WindowManager::GetCurrentWindow()->GetPrefs().height,
			};

			Renderer::DrawTexture((Texture*)(m_spriteList->data), &destRect, &srcRect);

			// draw cost if not bought
			srcRect = {0, 0, 40, 11};
			if (!(state & StoreItemStates::Bought))
			{
				Renderer::DrawTexture((Texture*)m_costTexture->data, &destRect, &srcRect);
			}
		}

		bool StoreItem::HandleEvent(EventTypes eventType, SDL_Event* event)
		{
			if (!(state & StoreItemStates::Disabled))
			{
				// only one callback per event type
				if (callbacks.find(eventType) != callbacks.end())
				{
					switch (eventType)
					{
						case EventTypes::GUIItemMouseOver:
						{
							if (!(state & StoreItemStates::Hover))
							{
								state = state + StoreItemStates::Hover;
								callbacks[eventType](event);
							}
							return true;
						}
						case EventTypes::GUIItemMouseButtonDown:
						{
							if (!(state & StoreItemStates::Pressed))
							{
								state = state + StoreItemStates::Pressed;
								callbacks[eventType](event);
							}
							return true;
						}
						case EventTypes::GUIItemMouseButtonUp:
						{
							if (state & StoreItemStates::Pressed)
							{
								state = state - StoreItemStates::Pressed;
								callbacks[eventType](event);
							}
							return true;
						}
						case EventTypes::GUIItemMouseOut:
						{
							if (isEnabled)
							{
								if (state & StoreItemStates::Hover)
								{
									state = state - StoreItemStates::Hover;
								}
								if (state & StoreItemStates::Pressed)
								{
									state = state - StoreItemStates::Pressed;
								}
								callbacks[eventType](event);
							}
							return true;
						}
						default:
						{
							callbacks[eventType](event);
							return true;
						}
					}
				}
			}

			return false;
		}

		void StoreItem::SetImage(const glm::uvec4& area) // set icon of what we buy
		{
			m_imageSource = area;
		}

		void StoreItem::ChangeCost(int cost)
		{
			std::stringstream stream;
			stream << cost;
			m_text = utf8::utf8to32(stream.str().c_str());
			stream.str("");
			stream.clear();
		}

		void StoreItem::SetupTexture()
		{
			SDL_Rect imageRect = {(int)m_imageSource.x, (int)m_imageSource.y, (int)m_imageSource.z, (int)m_imageSource.w};
			int textureWidth = layerArea.z * 4;
			int textureHeight = layerArea.w;

			// setup texture to draw on
			MSE_CORE_LOG("Button: requesting to create a texture");
			MSE_CORE_TRACE("Button_parentLayer = ", parentLayer);

			delete m_texture;

			m_texture = ResourceManager::CreateTexture(
				windowUser,
				windowUser->GetRenderer()->GetActiveRenderer(),
				textureWidth,
				textureHeight,
				0,
				32,
				{0, 0, 0, 0});
			MSE_CORE_LOG("Button: texture obtained");

			// still button
			SDL_FRect destRect = {0, 0, (float)layerArea.z, (float)layerArea.w};
			glm::uvec4 sourceStill = {600, 0, 40, 27};
			SDL_Rect sourceRect = {(int)sourceStill.x, (int)sourceStill.y, (int)sourceStill.z, (int)sourceStill.w};
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &imageRect);
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &sourceRect);
			// hover button
			glm::uvec4 sourceHover = {480, 0, 40, 27};
			destRect = {(float)layerArea.z, 0, (float)layerArea.z, (float)layerArea.w};
			sourceRect = {(int)sourceHover.x, (int)sourceHover.y, (int)sourceHover.z, (int)sourceHover.w};
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &imageRect);
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &sourceRect);
			// pressed button
			glm::uvec4 sourcePressed = {520, 0, 40, 27};
			destRect = {2*(float)layerArea.z, 0, (float)layerArea.z, (float)layerArea.w};
			sourceRect = {(int)sourcePressed.x, (int)sourcePressed.y, (int)sourcePressed.z, (int)sourcePressed.w};
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &imageRect);
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &sourceRect);
			// disabled button
			glm::uvec4 sourceDisabled = {600, 0, 40, 27};
			destRect = {3*(float)layerArea.z, 0, (float)layerArea.z, (float)layerArea.w};
			sourceRect = {(int)sourceDisabled.x, (int)sourceDisabled.y, (int)sourceDisabled.z, (int)sourceDisabled.w};
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &imageRect);
			Renderer::SurfaceDrawTexture((Texture*)(m_texture->data),
										 (Texture*)(m_spriteList->data),
										 &destRect,
										 &sourceRect);

			((Texture*)(m_texture->data))->Update();

			MSE_CORE_LOG("StoreItem: texture edited");
		}



		// Hint for traits and weapons
		HintWithCaption::HintWithCaption()
		{}

		HintWithCaption::HintWithCaption(
			Layer* layer,
			GUIItem* parent,
			const std::u32string& caption,
			const std::u32string& text,
			const glm::ivec4& area,
			const glm::uvec4& bgColor,
			const glm::uvec4& textColor,
			Texture* bgImage,
			int pxSize,
			bool border,
			const glm::uvec4& borderColor
		)
		{
			Init(layer,
				parent,
				caption,
				text,
				area,
				bgColor,
				textColor,
				bgImage,
				pxSize,
				border,
				borderColor
			);
		}

		void HintWithCaption::Init(
			Layer* layer,
			GUIItem* parent,
			const std::u32string& caption,
			const std::u32string& text,
			const glm::ivec4& area,
			const glm::uvec4& bgColor,
			const glm::uvec4& textColor,
			Texture* bgImage,
			int pxSize,
			bool border,
			const glm::uvec4& borderColor)
		{
			parentLayer = layer;
			windowUser = layer->GetWindow();
			layerArea = area;
			m_elementName = "Hint";

			m_caption = caption;
			m_text = text;
			m_pxSize = pxSize;
			layerArea = area;
			m_backgroundColor = bgColor;
			m_borderColor = borderColor;
			m_textColor = textColor;
			m_showBorder = border;
			isVisible = false;

			layerMask.resize(area.z * layerArea.w);
			for (size_t x = 0; x < (size_t)layerArea.z; ++x)
			{
				for (size_t y = 0; y < (size_t)layerArea.w; ++y)
				{
					layerMask[x + y*layerArea.z] = id;
				}
			}

			// init texture and draw upon it
			m_hintTexture = ResourceManager::CreateTexture(
				windowUser,
				windowUser->GetRenderer()->GetActiveRenderer(),
				layerArea.z,
				layerArea.w,
				0,
				32,
				{0, 0, 0, 0}
			);
			ChangeText(m_caption, m_text);

			// bind
			BindTo(parent);

			// controller
			// setup interaction
			// callbacks[EventTypes::GUIItemMouseButtonDown] = [&](SDL_Event* event){
			// };
   //
			// callbacks[EventTypes::GUIItemMouseButtonUp] = [&](SDL_Event* event){
			// };
   //
			// callbacks[EventTypes::GUIItemMouseOver] = [&](SDL_Event* event){
			// };
   //
			// callbacks[EventTypes::GUIItemMouseOut] = [&](SDL_Event* event){
			// };
		}

		HintWithCaption::~HintWithCaption()
		{
			UnBind(true);

			ResourceManager::DropResource(m_hintTexture, windowUser);
			m_hintTexture = nullptr;

			if (m_texture)
			{
				ResourceManager::DropResource(m_texture, windowUser);
				MSE_CORE_LOG("Hint: texture dropped");
			}
		}

		// general GUIItem interface
		void HintWithCaption::Display()
		{
			if (isEnabled && isVisible && m_hintTexture)
			{
				SDL_FRect destRect = {
					(float)layerArea.x / WindowManager::GetCurrentWindow()->GetPrefs().width,
					(float)layerArea.y / WindowManager::GetCurrentWindow()->GetPrefs().height,
					(float)layerArea.z / WindowManager::GetCurrentWindow()->GetPrefs().width,
					(float)layerArea.w / WindowManager::GetCurrentWindow()->GetPrefs().height,
				};

				SDL_Rect srcRect = {0, 0, layerArea.z, layerArea.w};

				Renderer::DrawTexture((Texture*)(m_hintTexture->data), &destRect, &srcRect);
			}
		}

		bool HintWithCaption::HandleEvent(EventTypes eventType, SDL_Event* event)
		{
			return false;
		}

		// unique Hint interface
		void HintWithCaption::ChangeText(const std::u32string& caption, const std::u32string& text)
		{
			if (m_hintTexture)
			{
				m_caption = caption;
				m_text = text;

				windowUser->GetRenderer()->SurfaceDrawRectFilled(
					(Texture*)m_hintTexture->data,
					{
						0,
						0,
						layerArea.z,
						layerArea.w
					},
					{
						(Uint8)m_borderColor.x,
						(Uint8)m_borderColor.y,
						(Uint8)m_borderColor.z,
						(Uint8)m_borderColor.w
					}
				);

				windowUser->GetRenderer()->SurfaceDrawRectFilled(
					(Texture*)m_hintTexture->data,
					{
						m_pxSize,
						m_pxSize,
						layerArea.z - 2*m_pxSize,
						layerArea.w - 2*m_pxSize
					},
					{
						(Uint8)m_backgroundColor.x,
						(Uint8)m_backgroundColor.y,
						(Uint8)m_backgroundColor.z,
						(Uint8)m_backgroundColor.w
					}
				);

				mse::Resource* bmpFont = mse::ResourceManager::UseResource(
					mse::ResourceType::FontBitmap,
					"./data/fonts/my8bit2.bmp",
					parentLayer->GetWindow()
				);
				windowUser->GetRenderer()->SurfaceDrawText(
					(Texture*)m_hintTexture->data,
					{
						2*m_pxSize,
						2*m_pxSize,
						layerArea.z - 4*m_pxSize,
						10*m_pxSize
					},
					m_pxSize,
					m_caption,
					bmpFont,
					{
						m_textColor.x,
						m_textColor.y,
						0,
						m_textColor.w
					},
					0
				);

				windowUser->GetRenderer()->SurfaceDrawText(
					(Texture*)m_hintTexture->data,
					{
						2*m_pxSize,
						10*m_pxSize + 2*m_pxSize,
						layerArea.z - 4*m_pxSize,
						layerArea.w - 10*m_pxSize - 4*m_pxSize
					},
					m_pxSize,
					m_text,
					bmpFont,
					m_textColor,
					0
				);

				MSE_TRACE("Hint Caption: ", utf8::utf32to8(m_caption));
				MSE_TRACE("Hint Text: ", utf8::utf32to8(m_text));

				((Texture*)(m_hintTexture->data))->Update();
			} else {
				MSE_LOG("Hint: no hintText initialized.");
			}
		}

		void HintWithCaption::BindTo(GUIItem* parent)
		{
			UnBind();

			if (parent)
			{
				// store original parent's callbacks to call'em later
				m_parent = parent;

				if (m_parent->callbacks.find(mse::EventTypes::GUIItemMouseOver) != m_parent->callbacks.end())
				{
					parent_callbacks[mse::EventTypes::GUIItemMouseOver] = m_parent->callbacks[mse::EventTypes::GUIItemMouseOver];
				}
				if (m_parent->callbacks.find(mse::EventTypes::GUIItemMouseMove) != m_parent->callbacks.end())
				{
					parent_callbacks[mse::EventTypes::GUIItemMouseMove] = m_parent->callbacks[mse::EventTypes::GUIItemMouseMove];
				}
				if (m_parent->callbacks.find(mse::EventTypes::GUIItemMouseOut) != m_parent->callbacks.end())
				{
					parent_callbacks[mse::EventTypes::GUIItemMouseOut] = m_parent->callbacks[mse::EventTypes::GUIItemMouseOut];
				}

				// override parent's callbacks
				m_parent->callbacks[mse::EventTypes::GUIItemMouseOver] = [&](SDL_Event* event)
				{
					MSE_TRACE("HintWithCaption parent: GuiItemMouseOver");
					MoveHintText(event);

					if (!isVisible)
					{
						isVisible = true;
					}

					if (parent_callbacks.find(mse::EventTypes::GUIItemMouseOver) != parent_callbacks.end())
					{
						parent_callbacks[mse::EventTypes::GUIItemMouseOver](event);
					}
				};

				m_parent->callbacks[mse::EventTypes::GUIItemMouseMove] = [&](SDL_Event* event)
				{
					MSE_TRACE("HintWithCaption parent: GuiItemMouseMove");
					MoveHintText(event);

					if (!isVisible)
					{
						isVisible = true;
					}

					if (parent_callbacks.find(mse::EventTypes::GUIItemMouseMove) != parent_callbacks.end())
					{
						parent_callbacks[mse::EventTypes::GUIItemMouseMove](event);
					}
				};

				m_parent->callbacks[mse::EventTypes::GUIItemMouseOut] = [&](SDL_Event* event)
				{
					MSE_TRACE("HintWithCaption parent: GuiItemMouseOut");
					MoveHintText(event);

					if (isVisible)
					{
						isVisible = false;
					}

					if (parent_callbacks.find(mse::EventTypes::GUIItemMouseOut) != parent_callbacks.end())
					{
						parent_callbacks[mse::EventTypes::GUIItemMouseOut](event);
					}
				};
			}
		}

		void HintWithCaption::UnBind(bool die)
		{
			if (m_parent && !die)
			{
				if (parent_callbacks.find(mse::EventTypes::GUIItemMouseOver) != parent_callbacks.end())
				{
					m_parent->callbacks[mse::EventTypes::GUIItemMouseOver] = parent_callbacks[mse::EventTypes::GUIItemMouseOver];
					parent_callbacks.erase(mse::EventTypes::GUIItemMouseOver);
				}
				if (parent_callbacks.find(mse::EventTypes::GUIItemMouseMove) != parent_callbacks.end())
				{
					m_parent->callbacks[mse::EventTypes::GUIItemMouseMove] = parent_callbacks[mse::EventTypes::GUIItemMouseMove];
					parent_callbacks.erase(mse::EventTypes::GUIItemMouseMove);
				}
				if (parent_callbacks.find(mse::EventTypes::GUIItemMouseOut) != parent_callbacks.end())
				{
					m_parent->callbacks[mse::EventTypes::GUIItemMouseOut] = parent_callbacks[mse::EventTypes::GUIItemMouseOut];
					parent_callbacks.erase(mse::EventTypes::GUIItemMouseOut);
				}
			}

			parent_callbacks.clear();

			m_parent = nullptr;
		}

		void HintWithCaption::MoveHintText(SDL_Event* event)
		{
			SDL_Point correctMousePos = {
				(int)roundf(event->motion.x / windowUser->GetScale().x),
				(int)roundf(event->motion.y / windowUser->GetScale().y)
			};

			if (windowUser->GetPrefs().width > correctMousePos.x + layerArea.z + 2)
			{
				layerArea.x = correctMousePos.x + 2;
			} else {
				layerArea.x = correctMousePos.x - layerArea.z - 2;
			}

			if (layerArea.x < 0)
			{
				layerArea.x = 0;
			}

			if (windowUser->GetPrefs().height > correctMousePos.y + layerArea.w + 2)
			{
				layerArea.y = correctMousePos.y + 2;
			} else {
				layerArea.y = correctMousePos.y - layerArea.w - 2;
			}

			if (layerArea.y < 0)
			{
				layerArea.y = 0;
			}

			MSE_TRACE("HintWithCaption::MoveHintText: ", layerArea.x, ", ", layerArea.y);
		}
	}
}
