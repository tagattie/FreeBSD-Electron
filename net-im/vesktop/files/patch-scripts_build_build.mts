--- scripts/build/build.mts.orig	2026-11-27 17:55:53 UTC
+++ scripts/build/build.mts
@@ -105,7 +105,7 @@ async function copyLibVesktop() {
 }
 
 async function copyLibVesktop() {
-    if (process.platform !== "linux") return;
+    if (process.platform !== "linux" && process.platform !== "freebsd") return;
 
     try {
         await copyNativeModule(
