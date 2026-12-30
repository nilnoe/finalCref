import { defineConfig } from 'vitepress'

// https://vitepress.dev/reference/site-config
export default defineConfig({
  title: "finalCref",
  description: "A VitePress Site",
  themeConfig: {
    // https://vitepress.dev/reference/default-theme-config
    search: {
      provider: 'local',
      options: {
        miniSearch: {
          searchOptions: {
            filter: (result) => result.titles.length === 0
          }
        }
      }
    },

    nav: [
      { text: 'Home', link: '/stdio/io_format_out' },
    ],

    sidebar: [
      {
        text: 'stdio.h', collapsed: false,
        items: [
          { text: 'printf', link: '/stdio/io_format_out' },
          { text: 'fprintf', link: '/stdio/io_format_out' },
          { text: 'sprintf', link: '/stdio/io_format_out' },
          { text: 'snprintf', link: '/stdio/io_format_out' },

          { text: 'vprintf', link: '/stdio/io_format_out_v' },
          { text: 'vfprintf', link: '/stdio/io_format_out_v' },
          { text: 'vsprintf', link: '/stdio/io_format_out_v' },
          { text: 'vsnprintf', link: '/stdio/io_format_out_v' },

          { text: 'scanf', link: '/stdio/io_format_in' },
          { text: 'fscanf', link: '/stdio/io_format_in' },
          { text: 'sscanf', link: '/stdio/io_format_in' },

          { text: 'fopen', link: '/stdio/io_file_access' },
          { text: 'freopen', link: '/stdio/io_file_access' },
          { text: 'fclose', link: '/stdio/io_file_access' },
          { text: 'fflush', link: '/stdio/io_file_access' },
          { text: 'setbuf', link: '/stdio/io_file_access' },
          { text: 'setvbuf', link: '/stdio/io_file_access' },

          { text: 'fread', link: '/stdio/io_block' },
          { text: 'fwrite', link: '/stdio/io_block' },

          { text: 'fgetc', link: '/stdio/io_char' },
          { text: 'getchar', link: '/stdio/io_char' },
          { text: 'getc', link: '/stdio/io_char' },
          { text: 'fputc', link: '/stdio/io_char' },
          { text: 'putchar', link: '/stdio/io_char' },
          { text: 'putc', link: '/stdio/io_char' },
          { text: 'ungetc', link: '/stdio/io_char' },

          { text: 'fgets', link: '/stdio/io_line' },
          { text: 'fputs', link: '/stdio/io_line' },
          { text: 'puts', link: '/stdio/io_line' },

          { text: 'fseek', link: '/stdio/io_file_pos' },
          { text: 'ftell', link: '/stdio/io_file_pos' },
          { text: 'rewind', link: '/stdio/io_file_pos' },

          { text: 'feof', link: '/stdio/io_error' },
          { text: 'ferror', link: '/stdio/io_error' },
          { text: 'clearerr', link: '/stdio/io_error' },
          { text: 'perror', link: '/stdio/io_error' },

          { text: 'remove', link: '/stdio/io_file_manage' },
          { text: 'rename', link: '/stdio/io_file_manage' },
          { text: 'tmpfile', link: '/stdio/io_file_manage' },
        ]
      },
      {
        text: 'stdarg.h', collapsed: false,
        items: [
          { text: 'va_list', link: '/stdarg/var_args' },
          { text: 'va_arg', link: '/stdarg/var_args' },
          { text: 'va_start', link: '/stdarg/var_args' },
          { text: 'va_end', link: '/stdarg/var_args' },
          { text: 'va_copy', link: '/stdarg/var_args' },
        ]
      }
    ],

    socialLinks: [
      { icon: 'github', link: 'https://github.com/nilnoe' }
    ]
  }
})
