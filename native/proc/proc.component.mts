/**
 * @file packages/@awesome-os/b8g/lib/proc/proc.component.mts
 * @description Standard Component Boundary for Process management subsystem in Awesome OS B8G.
 */

import path from 'node:path'
import { fileURLToPath } from 'node:url'
import {
  Component,
  type ComponentBuildOptions
} from '@component-manager/b8g-component'

import * as procModule from './proc.js'

export const dir = import.meta.dirname || path.dirname(fileURLToPath(import.meta.url))
export const name = 'proc'

export * from './proc.js'
export default procModule

export const blueprint = {
  name: 'proc',
  api: {}
}

export const api = blueprint.api

export async function build(options: ComponentBuildOptions = {}): Promise<{ dir: string }> {
  return { dir }
}

export class ProcComponent extends Component {
  constructor(compDir?: string) {
    super(compDir || dir)
    this._name = name
  }
}

export const component = new ProcComponent()
