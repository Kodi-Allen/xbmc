/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

namespace XFILE
{

/*!
 \brief While a thread has one of these, a call it makes to a server that doesn't answer waits for
 it, rather than fail after the timeout.

 For the library's jobs, which take a file or folder they can't find for gone, and for other work
 that would lose something if its database failed. NFS with libnfs 6.0 and later goes by it, on a
 connection it has already made, and so does a MySQL connection that is opened while it is active.
 */
class CWaitForServer
{
public:
  CWaitForServer() { ++m_count; }
  ~CWaitForServer() { --m_count; }
  CWaitForServer(const CWaitForServer&) = delete;
  CWaitForServer& operator=(const CWaitForServer&) = delete;

  static bool IsActive() { return m_count > 0; }

private:
  static inline thread_local unsigned int m_count{0};
};

} // namespace XFILE
