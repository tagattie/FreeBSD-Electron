--- ui/ozone/platform/wayland/host/wayland_connection.cc.orig	2026-10-19 21:50:55 UTC
+++ ui/ozone/platform/wayland/host/wayland_connection.cc
@@ -20,6 +20,7 @@
 #include "base/strings/string_util.h"
 #include "base/system/sys_info.h"
 #include "base/trace_event/trace_event.h"
+#include "build/build_config.h"
 #include "third_party/skia/include/core/SkBitmap.h"
 #include "ui/base/ui_base_features.h"
 #include "ui/events/devices/device_data_manager.h"
@@ -125,6 +126,9 @@
 }
 
 bool MinSupportedKernelForLinuxDrmSyncobj() {
+#if BUILDFLAG(IS_BSD)
+  return false;
+#else
   int major, minor, build;
   base::SysInfo::OperatingSystemVersionNumbers(&major, &minor, &build);
   // We use drm_syncobj_eventfd_ioctl and DRM_SYNCOBJ_WAIT_FLAGS_WAIT_AVAILABLE
@@ -134,6 +138,7 @@
   // kernel version to 6.11 to avoid using buggy implementation that may cause
   // stability issues.
   return major > 6 || (major == 6 && minor >= 11);
+#endif
 }
 
 }  // namespace
