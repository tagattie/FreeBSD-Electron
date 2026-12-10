--- packages/desktop/src/renderer/src/util/index.ts.orig	2026-12-01 17:12:03 UTC
+++ packages/desktop/src/renderer/src/util/index.ts
@@ -199,4 +199,4 @@ export const isWindows = platform === 'win32'
   ''
 export const isMac = platform === 'darwin'
 export const isWindows = platform === 'win32'
-export const isLinux = platform === 'linux'
+export const isLinux = platform === 'linux' || platform === 'freebsd'
