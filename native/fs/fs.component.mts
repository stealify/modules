/**
 * @file packages/@awesome-os/b8g/lib/fs/fs.component.mts
 * @description Standard Component Boundary for File System Subsystem in Awesome OS B8G.
 */

import path from 'node:path'
import { fileURLToPath } from 'node:url'
import {
  Component,
  type ComponentBuildOptions
} from '@component-manager/b8g-component'

import * as fsModule from './fs.mts'

export const dir = import.meta.dirname || path.dirname(fileURLToPath(import.meta.url))
export const name = 'fs'

export * from './fs.mts'
export default fsModule

export const blueprint = {
  name: 'fs',
  api: {}
}

export const api = blueprint.api

export async function build(options: ComponentBuildOptions = {}): Promise<{ dir: string }> {
  return { dir }
}

export class FsComponent extends Component {
  constructor(compDir?: string) {
    super(compDir || dir)
    this._name = name
  }
}

export const component = new FsComponent()
