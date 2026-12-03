const api = {
  main: {
    parameters: ['i32', 'pointer'],
    pointers: [, 'char**'],
    result: 'i32',
    name: 'lo_main'
  },
  main_run: {
    parameters: ['i32', 'pointer', 'pointer'],
    pointers: [, 'char**', 'const lo_main_config_t*'],
    result: 'i32',
    name: 'lo_main_run'
  }
}

const includes = ['lo_main.h']

export { api, includes }
