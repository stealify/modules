/**
 * @file packages/@awesome-os/b8g/lib/pico/pico.js
 * @description Runtime JavaScript wrapper for the Pico HTTP parser native component.
 */

const host = (typeof globalThis !== 'undefined' ? (globalThis.host || globalThis.b8g || globalThis.lo) : null)
  || (typeof b8g !== 'undefined' ? b8g : null)
  || (typeof lo !== 'undefined' ? lo : {})

const picoMod = (host.load && host.load('pico')) || (host.library && host.library('pico')) || {}
export const pico = picoMod.pico || picoMod

export default pico
