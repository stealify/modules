/**
 * @file index.js
 * @description Dynamic Node.js native addon (.node) loader for Awesome OS.
 *              Loads and executes N-API native addons in the B8G V8 engine.
 */

import {
  loadNodeAddonComponent,
  loadNodeAddon,
  load
} from './component.mts'

export {
  loadNodeAddonComponent,
  loadNodeAddon,
  load
}

export default loadNodeAddon
