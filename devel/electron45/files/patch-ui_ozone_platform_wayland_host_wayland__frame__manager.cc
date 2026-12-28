--- ui/ozone/platform/wayland/host/wayland_frame_manager.cc.orig	2026-10-19 21:50:55 UTC
+++ ui/ozone/platform/wayland/host/wayland_frame_manager.cc
@@ -5,7 +5,9 @@
 #include "ui/ozone/platform/wayland/host/wayland_frame_manager.h"
 
 #include <presentation-time-client-protocol.h>
+#if !BUILDFLAG(IS_BSD)
 #include <sync/sync.h>
+#endif
 
 #include <cstdint>
 #include <variant>
@@ -496,8 +498,10 @@ std::optional<bool> WaylandFrameManager::ApplySurfaceC
   surface->UpdateBufferDamageRegion(
       gfx::ToEnclosingRectIgnoringError(surface_damage));
 
+#if !BUILDFLAG(IS_BSD)
   if (!config.access_fence_handle.is_null())
     surface->set_acquire_fence(std::move(config.access_fence_handle));
+#endif
 
   bool needs_commit = false;
 
@@ -529,6 +533,9 @@ std::optional<bool> WaylandFrameManager::ApplySurfaceC
       case WaylandBufferHandle::SyncMethod::kNone:
         break;
       case WaylandBufferHandle::SyncMethod::kSyncobj:
+#if BUILDFLAG(IS_BSD)
+        LOG(WARNING) << "WaylandBufferHandle::SyncMethod::kSyncobj is not supported!";
+#endif
         surface->RequestExplicitRelease(
             base::BindOnce(&WaylandFrameManager::OnExplicitBufferRelease,
                            weak_factory_.GetWeakPtr(), surface));
@@ -536,6 +543,9 @@ std::optional<bool> WaylandFrameManager::ApplySurfaceC
       case WaylandBufferHandle::SyncMethod::kDMAFence:
         [[fallthrough]];
       case WaylandBufferHandle::SyncMethod::kImplicit:
+#if BUILDFLAG(IS_BSD)
+        LOG(WARNING) << "WaylandBufferHandle::SyncMethod::kSyncobj is not supported!";
+#endif
         buffer_handle->set_buffer_released_callback(
             base::BindOnce(&WaylandFrameManager::OnWlBufferRelease,
                            weak_factory_.GetWeakPtr(), surface),
@@ -781,8 +791,10 @@ void WaylandFrameManager::OnExplicitBufferRelease(Wayl
 
       if (fence.is_valid()) {
         if (frame->merged_release_fence_fd.is_valid()) {
+#if !BUILDFLAG(IS_BSD)
           frame->merged_release_fence_fd.reset(sync_merge(
               "", frame->merged_release_fence_fd.get(), fence.get()));
+#endif
         } else {
           frame->merged_release_fence_fd = std::move(fence);
         }
@@ -820,8 +832,10 @@ void WaylandFrameManager::OnWlBufferRelease(WaylandSur
 
         if (fence.is_valid()) {
           if (frame->merged_release_fence_fd.is_valid()) {
+#if !BUILDFLAG(IS_BSD)
             frame->merged_release_fence_fd.reset(sync_merge(
                 "", frame->merged_release_fence_fd.get(), fence.get()));
+#endif
           } else {
             frame->merged_release_fence_fd = std::move(fence);
           }
@@ -1158,8 +1172,13 @@ void WaylandFrameManager::EvaluateShouldSkipFrameCallb
   // [2] https://gitlab.gnome.org/GNOME/mutter/-/issues/3663.
   // [3]
   // https://gitlab.gnome.org/GNOME/mutter/-/merge_requests/3019/diffs#0d2bb2c9a5b108a9e8d01556d3f3bf5d3e4ecca2_115_117
+  //
+  // The same applies while a configure event is unacknowledged: mutter holds the
+  // frame callback back until it gets the acknowledgement, and that goes out
+  // with the next frame, so waiting for the callback would never end.
   should_skip_frame_callbacks_ =
-      video_capture_count_ > 0 && frame_callback_freeze_detected_;
+      (video_capture_count_ > 0 || window_->HasUnacknowledgedConfigure()) &&
+      frame_callback_freeze_detected_;
 
   if (!prev_skip_frame_callbacks && should_skip_frame_callbacks_) {
     DVLOG(1) << "surface=" << window_->root_surface()->get_surface_id()
