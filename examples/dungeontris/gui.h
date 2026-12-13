#ifndef DUNGEONTRIS_GUI_H
#define DUNGEONTRIS_GUI_H

#include "mse/systems/resources/resource_manager.h"
#include <mse/systems/windows/layers/gui/guiitem.h>
#include <mse/systems/windows/layers/gui/items/button.h>
#include <mse/systems/windows/layers/gui/items/text.h>

namespace mse
{
	namespace gui
	{
		namespace StoreItemStates
		{
			enum StoreItemStatesEnum
			{
				Disabled	= 0b00000001,	// 1
				Idle		= 0b00000010,	// 2
				Hover		= 0b00000100,	// 4
				Pressed		= 0b00001000,	// 8
				Bought		= 0b00010000,	// 16
				Equipped	= 0b00100000	// 32
			};
		}

		// basically, a different kind of button
		class StoreItem : public GUIItem
		{
		public:
			// general initialization
			StoreItem();
			StoreItem(
				Layer* layer,
				const glm::uvec4& area, // where to place the item on layer
				const glm::uvec4& image,// what to place on layer (from screen-images.png)
				int cost 				// item cost
			);
			void Init(Layer* layer, const glm::uvec4& area, const glm::uvec4& image, int cost);
			virtual ~StoreItem();

			// general GUIItem interface
			virtual void Display() override;
			virtual bool HandleEvent(EventTypes eventType, SDL_Event* event) override;

			// unique StoreItem interface
			void SetImage(const glm::uvec4& area); // set icon of what we buy
			void ChangeCost(int cost);

			int state = StoreItemStates::Idle;

		protected:
			// sprite-based
			Resource* m_spriteList = nullptr;
			Resource* m_font = nullptr;
			Resource* m_costTexture = nullptr;

			glm::uvec4 m_imageSource = {0, 0, 0, 0}; // icon set with SetImage
			std::u32string m_text = U"";

			void SetupTexture();
		};

		// hints for traits and weapons
		class HintWithCaption : public GUIItem
		{
		public:
			using func = std::function<void(SDL_Event*)>;

			// general initialization
			HintWithCaption();
			HintWithCaption(Layer* layer,
				GUIItem* parent,
				const std::u32string& caption,
				const std::u32string& text,
				const glm::ivec4& area,
				const glm::uvec4& bgColor,
				const glm::uvec4& textColor,
				Texture* bgImage = nullptr,
				int pxSize = 1,
				bool border = true,
				const glm::uvec4& borderColor = {255, 255, 255, 255}
			);
			void Init(Layer* layer,
				GUIItem* parent,
				const std::u32string& caption,
				const std::u32string& text,
				const glm::ivec4& area,
				const glm::uvec4& bgColor,
				const glm::uvec4& textColor,
				Texture* bgImage = nullptr,
				int pxSize = 1,
				bool border = false,
				const glm::uvec4& borderColor = {255, 255, 255, 255}
			);
			virtual ~HintWithCaption();

			// general GUIItem interface
			virtual void Display() override;
			virtual bool HandleEvent(EventTypes eventType, SDL_Event* event) override;

			// unique Hint interface
			// bool showBorder = false;
			// std::vector<GUIItem> elements = {};

			void ChangeText(const std::u32string& caption, const std::u32string& text);
			void BindTo(GUIItem* parent);
			void UnBind(bool die = false);

		protected:
			void MoveHintText(SDL_Event* event);
			std::u32string m_caption = U"";
			std::u32string m_text = U"";

			Resource* m_hintTexture = nullptr;

			int m_pxSize = 1;
			glm::uvec4 m_backgroundColor = {0, 0, 0, 0};
			glm::uvec4 m_borderColor = {255, 255, 255, 255};
			glm::uvec4 m_textColor = {223, 223, 223, 255};
			bool m_showBorder = false;

			std::unordered_map<EventTypes, func> parent_callbacks = {};
			GUIItem* m_parent = nullptr;
			Texture* m_backgroundImage = nullptr;
		};
	}
}

#endif
