/* Copyright (c) 2026 General Atomics. Apache-2.0.
 * TreeFileIo backend for pelican:// (and other libfdpio2 URL schemes),
 * loaded by treeshr as image "MdsTreeFilePELICAN" exporting "FileIo". */
#include <pthread.h>
#include <stdint.h>
#include <sys/types.h>

#include <fdpio.h>
#include "treefileio.h"   /* vendored MDSplus ABI contract; see include/ */

#ifndef TreeSUCCESS
#define TreeSUCCESS 1
#endif
#ifndef TreeLOCK_FAILURE
#define TreeLOCK_FAILURE 0
#endif
/* MDS_IO_LOCK_* mask bits (match treeshr). */
#define PEL_LOCK_MASK 0x3
#define PEL_LOCK_RD   1

static pthread_once_t g_init_once = PTHREAD_ONCE_INIT;
static void init_fn(void) { fdpio_init(); }

static int pel_open(const char *filename, int options, mode_t mode)
{
  pthread_once(&g_init_once, init_fn);
  return fdpio_open(filename, options, mode);
}
static int pel_close(int fd) { return fdpio_close(fd); }
static ssize_t pel_read(int fd, void *b, size_t n) { return fdpio_read(fd, b, n); }
static ssize_t pel_write(int fd, const void *b, size_t n)
{
  return fdpio_write(fd, b, n);
}
static off_t pel_lseek(int fd, off_t off, int whence)
{
  return fdpio_lseek(fd, off, whence);
}
/* Read-only HTTP source: succeed (no-op) for read/unlock, fail write locks. */
static int pel_lock(int fd, off_t offset, size_t size, int mode_in, int *deleted)
{
  (void)fd; (void)offset; (void)size;
  if (deleted) *deleted = 0;
  int mode = mode_in & PEL_LOCK_MASK;
  return (mode == 0 || mode == PEL_LOCK_RD) ? TreeSUCCESS : TreeLOCK_FAILURE;
}

static const TreeFileIo pel_io = {
    pel_open, pel_close, pel_read, pel_write, pel_lseek, pel_lock,
    /* .mmap_capable = */ 0};

__attribute__((visibility("default")))
const TreeFileIo *FileIo(void) { return &pel_io; }
