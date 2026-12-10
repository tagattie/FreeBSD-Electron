--- electron/indicator.ts.orig	2026-12-06 11:57:15 UTC
+++ electron/indicator.ts
@@ -67,7 +67,7 @@ const IS_MAC = process.platform === 'darwin';
 let _isListenersInitialized = false;
 
 const IS_MAC = process.platform === 'darwin';
-const IS_LINUX = process.platform === 'linux';
+const IS_LINUX = process.platform === 'linux' || process.platform === 'freebsd';
 const IS_WINDOWS = process.platform === 'win32';
 
 // No tray-icon GUID on Windows, for any channel.
