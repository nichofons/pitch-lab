// @ts-check
import { defineConfig } from "astro/config";

// Served from GitHub Pages at /pitch-lab/.
export default defineConfig({
  site: "https://nichofons.github.io",
  base: "/pitch-lab",
  trailingSlash: "always",
});
