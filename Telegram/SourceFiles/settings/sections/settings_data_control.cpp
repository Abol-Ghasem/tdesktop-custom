/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "settings/sections/settings_data_control.h"

#include "core/application.h"
#include "core/core_settings.h"
#include "lang/lang_keys.h"
#include "settings/sections/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "ui/vertical_list.h"

#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

namespace Settings {
namespace {

using namespace Builder;

void BuildDataControlContent(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle({
		.id = u"data_control/options"_q,
		.title = tr::lng_settings_data_control_subtitle(),
		.keywords = {
			u"data"_q,
			u"saving"_q,
			u"profile"_q,
			u"userpic"_q,
		},
	});

	auto &settings = Core::App().settings();
	const auto blockUserpics = builder.addButton({
		.id = u"data_control/block_userpics"_q,
		.title = tr::lng_settings_data_control_block_userpics(),
		.st = &st::settingsButtonNoIcon,
		.toggled = settings.blockUserpicsValue(),
		.keywords = {
			u"profile"_q,
			u"photo"_q,
			u"avatar"_q,
			u"userpic"_q,
		},
	});
	if (blockUserpics) {
		blockUserpics->toggledValue(
		) | rpl::filter([=](bool enabled) {
			return (enabled != Core::App().settings().blockUserpics());
		}) | rpl::on_next([=](bool enabled) {
			Core::App().settings().setBlockUserpics(enabled);
			Core::App().saveSettingsDelayed();
		}, blockUserpics->lifetime());
	}

	builder.addSkip();
	builder.addDividerText(tr::lng_settings_data_control_block_userpics_about());
}

class DataControl : public Section<DataControl> {
public:
	DataControl(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();

};

const auto kMeta = BuildHelper({
	.id = DataControl::Id(),
	.parentId = MainId(),
	.title = &tr::lng_settings_data_control,
	.icon = &st::menuIconNetwork,
}, [](SectionBuilder &builder) {
	BuildDataControlContent(builder);
});

const SectionBuildMethod kDataControlSection = kMeta.build;

DataControl::DataControl(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

rpl::producer<QString> DataControl::title() {
	return tr::lng_settings_data_control();
}

void DataControl::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);

	build(content, kDataControlSection);

	Ui::ResizeFitChild(this, content);
}

} // namespace

Type DataControlId() {
	return DataControl::Id();
}

} // namespace Settings
