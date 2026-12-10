--- packages/desktop/src/main/config.ts.orig	2026-12-01 17:12:03 UTC
+++ packages/desktop/src/main/config.ts
@@ -3,7 +3,7 @@ export const isWindows: boolean = process.platform ===
 
 export const isOsx: boolean = process.platform === 'darwin'
 export const isWindows: boolean = process.platform === 'win32'
-export const isLinux: boolean = process.platform === 'linux'
+export const isLinux: boolean = (process.platform === 'linux' || process.platform === 'freebsd')
 
 // The dev server must load document-local file:// images from an HTTP origin.
 const webSecurity = !import.meta.env.DEV
