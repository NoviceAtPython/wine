/*
 * Unit tests for system information functions
 *
 * Copyright 2026 NoviceAtPython
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#include <stdarg.h>

#include <windows.h>

#include "wine/test.h"

static void test_GetIntegratedDisplaySize(void)
{
    HRESULT (WINAPI *pGetIntegratedDisplaySize)(double *);
    HMODULE mod;
    HRESULT hr;
    double size;

    /* forzahorizon6.exe imports this through api-ms-win-core-sysinfo-l1-2-3.dll;
     * make sure the export resolves through that exact apiset. */
    mod = LoadLibraryA("api-ms-win-core-sysinfo-l1-2-3.dll");
    ok(mod != NULL, "could not load api-ms-win-core-sysinfo-l1-2-3.dll, error %lu\n", GetLastError());
    if (!mod) return;

    pGetIntegratedDisplaySize = (void *)GetProcAddress(mod, "GetIntegratedDisplaySize");
    ok(pGetIntegratedDisplaySize != NULL,
       "GetIntegratedDisplaySize not exported by api-ms-win-core-sysinfo-l1-2-3.dll, error %lu\n",
       GetLastError());
    if (!pGetIntegratedDisplaySize)
    {
        FreeLibrary(mod);
        return;
    }

    /* A NULL output pointer must be rejected, not dereferenced. */
    hr = pGetIntegratedDisplaySize(NULL);
    ok(hr == E_INVALIDARG, "GetIntegratedDisplaySize(NULL) returned %#lx, expected E_INVALIDARG\n", hr);

    /* A valid pointer must not crash and must return either success with a
     * positive size, or a sane failure HRESULT on hosts with no integrated
     * panel (no fabricated success). */
    size = -1.0;
    hr = pGetIntegratedDisplaySize(&size);
    ok(hr == S_OK || hr == E_NOTIMPL || hr == E_FAIL ||
       hr == HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED) ||
       hr == HRESULT_FROM_WIN32(ERROR_NOT_FOUND),
       "GetIntegratedDisplaySize(&size) returned unexpected hr %#lx\n", hr);
    if (hr == S_OK)
        ok(size > 0.0, "expected a positive integrated display size, got %f\n", size);

    FreeLibrary(mod);
}

START_TEST(sysinfo)
{
    test_GetIntegratedDisplaySize();
}
