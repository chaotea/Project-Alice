#pragma once

#include <algorithm>
#include <limits>
#include "gui_element_types.hpp"
#include "gui_templates.hpp"

namespace ui {

// A classic Victoria 2 slider for a 0-100 national setting (taxes, spending, logistics consumption).
// Derived classes say how to read the setting and its bounds, and how to change it.
class setting_slider : public scrollbar {
public:
	int32_t category = -1;

	virtual bool has_setting(sys::state& state) noexcept = 0;
	virtual int32_t current_value(sys::state& state) noexcept = 0;
	virtual int32_t minimum(sys::state& state) noexcept = 0;
	virtual int32_t maximum(sys::state& state) noexcept = 0;
	virtual void commit(sys::state& state, int32_t value) noexcept = 0;

	// stretch the track so the whole control is `width` pixels wide
	void set_width(int32_t width) noexcept {
		if(!track || !right || base_data.size.x == width)
			return;
		settings.track_size = std::max(width - 2 * settings.buttons_size, 2 * settings.buttons_size);
		track->base_data.size.x = int16_t(settings.track_size);
		right->base_data.position.x = int16_t(settings.track_size + settings.buttons_size);
		base_data.size.x = int16_t(settings.track_size + 2 * settings.buttons_size);
	}

	void on_update(sys::state& state) noexcept override {
		if(!has_setting(state))
			return;
		mutable_scrollbar_settings new_settings;
		new_settings.lower_value = 0;
		new_settings.upper_value = 100;
		new_settings.using_limits = true;
		new_settings.lower_limit = std::clamp(minimum(state), 0, 100);
		new_settings.upper_limit = std::clamp(maximum(state), new_settings.lower_limit, 100);
		change_settings(state, new_settings);
		// don't yank the slider back to the old value while the player is dragging it
		if(state.ui_state.drag_target != slider)
			update_raw_value(state, current_value(state));
	}
	void on_value_change(sys::state& state, int32_t v) noexcept override {
		// while dragging, only send the command when the drag ends
		if(state.ui_state.drag_target != slider)
			commit(state, std::clamp(raw_value(), 0, 100));
	}
	void on_drag_finish(sys::state& state) noexcept override {
		commit(state, std::clamp(raw_value(), 0, 100));
	}
};

template<typename T>
std::unique_ptr<T> make_setting_slider(sys::state& state, element_base* parent) {
	auto result = make_element_by_type<T>(state, "alice_domestic_investment_slider");
	if(result)
		result->parent = parent;
	return result;
}

// Put the slider where the -10/-1/+1/+10 step buttons of a generated section header were laid out, with the
// setting's number to its right. The header's layout is rebuilt on every update, so call this after each one.
inline void replace_step_buttons_with_slider(sys::state& state, std::vector<element_base*>& children, setting_slider* slider,
	element_base* llbutton, element_base* lbutton, element_base* rbutton, element_base* rrbutton, element_base* amount) {

	if(!slider || !llbutton || !lbutton || !rbutton || !rrbutton || !amount)
		return;
	if(!llbutton->is_visible() || !slider->has_setting(state))
		return;

	element_base* controls[] = { llbutton, lbutton, rbutton, rrbutton, amount };
	int32_t left = std::numeric_limits<int32_t>::max();
	int32_t right = std::numeric_limits<int32_t>::min();
	for(auto c : controls) {
		left = std::min(left, int32_t(c->base_data.position.x));
		right = std::max(right, int32_t(c->base_data.position.x + c->base_data.size.x));
	}
	llbutton->set_visible(state, false);
	lbutton->set_visible(state, false);
	rbutton->set_visible(state, false);
	rrbutton->set_visible(state, false);

	auto amount_width = int32_t(amount->base_data.size.x);
	amount->base_data.position.x = int16_t(right - amount_width);
	slider->set_width(std::max(right - amount_width - 4 - left, 80));
	slider->base_data.position.x = int16_t(left);
	slider->base_data.position.y = int16_t(llbutton->base_data.position.y + llbutton->base_data.size.y / 2 - slider->base_data.size.y / 2);
	children.push_back(slider);
	slider->impl_on_update(state);
}

} // namespace ui
