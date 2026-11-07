#pragma once
// MotionBox needs VLOG, provided by the same Abseil logger as ABSL_LOG.
// This standalone port avoids a second logging runtime (glog).
#include "absl/log/log.h"
