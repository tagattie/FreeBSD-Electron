--- ui/ozone/platform/wayland/host/wayland_window.h.orig	2026-10-19 21:50:55 UTC
+++ ui/ozone/platform/wayland/host/wayland_window.h
@@ -188,6 +188,11 @@ class WaylandWindow : public PlatformWindow,
 
   bool received_configure_event() const { return received_configure_event_; }
 
+  // Whether a configure event still waits for a frame that acknowledges it.
+  bool HasUnacknowledgedConfigure() const {
+    return !in_flight_requests_.empty();
+  }
+
   // Remove WaylandOutput associated with WaylandSurface of this window.
   void RemoveEnteredOutput(uint32_t output_id);
 
