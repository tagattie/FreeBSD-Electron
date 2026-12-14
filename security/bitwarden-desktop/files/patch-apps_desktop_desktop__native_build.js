--- apps/desktop/desktop_native/build.js.orig	2026-12-08 21:20:29 UTC
+++ apps/desktop/desktop_native/build.js
@@ -12,6 +12,8 @@ const rustTargetsMap = {
     "aarch64-apple-darwin":       { nodeArch: 'arm64', platform: 'darwin' },
     'x86_64-unknown-linux-gnu':   { nodeArch: 'x64',   platform: 'linux'  },
     'aarch64-unknown-linux-gnu':  { nodeArch: 'arm64', platform: 'linux'  },
+    'x86_64-unknown-freebsd':     { nodeArch: 'x64',   platform: 'freebsd' },
+    'aarch64-unknown-freebsd':    { nodeArch: 'arm64', platform: 'freebsd' },
 }
 
 // Ensure the dist directory exists
@@ -129,7 +131,7 @@ function buildProcessIsolation() {
 }
 
 function buildProcessIsolation() {
-    if (process.platform !== "linux") {
+    if (process.platform !== "linux" && process.platform !== "freebsd") {
         return;
     }
 
