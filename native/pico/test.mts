/**
 * @file packages/@awesome-os/b8g/lib/pico/test.mts
 * @description Independent test runner for the Pico HTTP parser component.
 */

import { test } from './pico.mts'

async function run() {
  console.log('[pico:test] Starting independent component verification...')
  try {
    const ok = await test()
    if (ok) {
      console.log('[pico:test] SUCCESS: pico component is fully operational.')
    }
  } catch (err: any) {
    console.error('[pico:test] FAILED:', err?.message || err, err?.stack || '')
  }
}

await run()
