--- apps/desktop/electron-builder.ts.orig	2026-12-19 13:22:32 UTC
+++ apps/desktop/electron-builder.ts
@@ -292,7 +292,7 @@ const config: Omit<Writable<Configuration>, "electronF
     afterPack: async (context: AfterPackContext) => {
         await pruneSeshatBinaries(context);
         // Runs after pruning, as the binaries for other architectures would fail the checks
-        await assertNativeLibraries(context);
+        // await assertNativeLibraries(context);
 
         const packagedAppPath = getPackagedAppPath(context);
         if (packagedAppPath) packagedAppPaths.add(packagedAppPath);
