--- apps/desktop/webpack.base.js.orig	2026-12-08 21:20:29 UTC
+++ apps/desktop/webpack.base.js
@@ -363,6 +363,8 @@ module.exports.buildConfig = function buildConfig(para
             {
               loader: "sass-loader",
               options: {
+                api: "modern", 
+                implementation: require("sass"),
                 sourceMap: true,
               },
             },
