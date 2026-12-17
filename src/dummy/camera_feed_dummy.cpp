#include "camera_feed_dummy.h"

CameraFeedDummy::CameraFeedDummy(CameraFeedExtension *feed) :
		extension::CameraFeed(feed) {}

CameraFeedDummy::~CameraFeedDummy() = default;

TypedArray<Dictionary> CameraFeedDummy::get_formats() const {
	TypedArray<Dictionary> formats;
	Dictionary sentinel;
	sentinel["format"] = "dummy-sentinel-not-a-camera";
	sentinel["width"] = 0;
	sentinel["height"] = 0;
	formats.append(sentinel);
	return formats;
}

bool CameraFeedDummy::set_format(int p_index, const Dictionary &p_parameters) {
	if (p_index != 0) {
		return false;
	}
	selected_format = p_index;
	return true;
}

CameraFeedExtension::CameraFeedExtension() {
	impl = std::make_unique<CameraFeedDummy>(this);
}
