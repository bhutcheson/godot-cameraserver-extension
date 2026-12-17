#ifndef CAMERA_FEED_DUMMY_H
#define CAMERA_FEED_DUMMY_H

#include "camera_feed.h"

class CameraFeedDummy : public extension::CameraFeed {
public:
	CameraFeedDummy(CameraFeedExtension *feed);
	~CameraFeedDummy();

	// SUP-312 test sentinel: ONE synthetic format, named for what it is, so a test can tell the extension's answer from the engine's
	// (the engine answers []). set_format accepts only its index and records it. No frame is ever produced. The dummy backend is
	// shipped on Linux only, where the app never constructs this extension (CameraFrameSource.EXTENSION_PLATFORMS is Windows).
	bool set_format(int p_index, const Dictionary &p_parameters) override;
	TypedArray<Dictionary> get_formats() const override;
};

#endif
