/**
 * @file packages/@awesome-os/b8g/lib/loop/loop.component.mts
 * @description Standard Component Boundary for Loop event engine subsystem in Awesome OS B8G.
 */

import path from 'node:path'
import { fileURLToPath } from 'node:url'
import {
  Component,
  type ComponentBuildOptions
} from '@component-manager/b8g-component'

import * as loopModule from './loop.mts'

export const dir = import.meta.dirname || path.dirname(fileURLToPath(import.meta.url))
export const name = 'loop'

export * from './loop.mts'
export default loopModule

export const blueprint = {
  name: 'loop',
  api: {}
}

export const api = blueprint.api

export async function build(options: ComponentBuildOptions = {}): Promise<{ dir: string }> {
  return { dir }
}

export class LoopComponent extends Component {
  constructor(compDir?: string) {
    super(compDir || dir)
    this._name = name
  }
}

export const component = new LoopComponent()
