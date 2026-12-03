import { defineConfig } from 'vite'
import react from '@vitejs/plugin-react'
import { resolve } from 'path'
import fs from 'fs'

// Guarantees gitignored local Arduino `secrets.h` files inside `public/` are never copied into `dist/` builds
function stripFirmwareSecretsPlugin() {
  return {
    name: 'strip-firmware-secrets',
    closeBundle() {
      const target = resolve(__dirname, 'dist/college/iot-vehicle-telemetry/firmware/main/secrets.h')
      if (fs.existsSync(target)) {
        fs.unlinkSync(target)
      }
    },
  }
}

// https://vitejs.dev/config/
export default defineConfig({
  plugins: [react(), stripFirmwareSecretsPlugin()],
  build: {
    modulePreload: {
      resolveDependencies(filename, deps) {
        if (filename.includes('store')) {
          return deps.filter((d) => !d.includes('vendor-three'))
        }
        return deps
      },
    },
    rollupOptions: {
      input: {
        main: resolve(__dirname, 'index.html'),
        store: resolve(__dirname, 'store.html'),
      },
      output: {
        manualChunks(id) {
          if (id.includes('node_modules')) {
            if (
              id.includes('/react/') ||
              id.includes('\\react\\') ||
              id.includes('/react-dom/') ||
              id.includes('\\react-dom\\') ||
              id.includes('react-router') ||
              id.includes('scheduler')
            ) {
              return 'vendor-react'
            }
            if (id.includes('framer-motion')) {
              return 'vendor-motion'
            }
            if (id.includes('@supabase')) {
              return 'vendor-supabase'
            }
            if (id.includes('three') || id.includes('@react-three') || id.includes('maath')) {
              return 'vendor-three'
            }
          }
        },
      },
    },
  },
})

