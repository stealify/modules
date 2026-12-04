/**
 * @file packages/@awesome-os/b8g/lib/v8.js
 * @description Backward compatibility facade delegating to the co-located v8 component.
 */

export * from './v8/v8.mts'
export { default } from './v8/v8.mts'

export {
  createSnapshot,
  createSnapshotFromFile,
  loadSnapshot,
  captureHotSnapshot,
  branchSnapshot,
  SnapshotBlob
} from './snapshot.js'
export * as patch from './v8/patch.js'
