/*
 * PALE - Pointer Assertion Logic Engine
 * Copyright (C) 2000-2007 Anders Moeller <amoeller@brics.dk>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the  Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307,
 * USA.
 */

#include "tree.h"
#include "misc.h"
#include "code.h"

static IntList **append(int i, IntList **next)
{
  IntList *y = NEW(IntList);
  y->i = i;
  y->next = 0;
  if (next)
    *next = y;
  return &y->next;
}

IntList *storeIndices()
{
  IntList *x = NEW(IntList);
  IntList **xx = &x->next;
  Declaration *d;
  Field *f;
  x->i = _memfailed;
  x->next = 0;
  xx = append(_assertfailed, xx);
  for (d = decl; d; d = d->prev) {
    if ((d->kind==declDATAVAR || d->kind==declPOINTERVAR || d->kind==declBOOLVAR) && 
	existsDecl(d, current_transduce->u.transduce.activedecls))
      xx = append(d->index, xx);
    else if (d->kind==declTYPE && d->u.type.inuse_data)
      for (f = d->u.type.field; f; f = f->prev)
	xx = append(f->index, xx);
  }
  return x;
}

void restoreIndices(IntList *x)
{
  Declaration *d;
  Field *f;
  _memfailed = x->i;
  x = x->next;
  _assertfailed = x->i;
  x = x->next;
  for (d = decl; d; d = d->prev) {
    if ((d->kind==declDATAVAR || d->kind==declPOINTERVAR || d->kind==declBOOLVAR) && 
	existsDecl(d, current_transduce->u.transduce.activedecls)) {
      d->index = x->i;
      x = x->next;
    }
    else if (d->kind==declTYPE && d->u.type.inuse_data)
      for (f = d->u.type.field; f; f = f->prev) {
	f->index = x->i;
	x = x->next;
      }
  }
}

void resetIndices()
{
  Declaration *d;
  Field *f;
  _memfailed = 0;
  _assertfailed = 0;
  for (d = decl; d; d = d->prev)
    if ((d->kind==declDATAVAR || d->kind==declPOINTERVAR || d->kind==declBOOLVAR) && 
	existsDecl(d, current_transduce->u.transduce.activedecls))
      d->index = 0;
    else if (d->kind==declTYPE && d->u.type.inuse_data)
      for (f = d->u.type.field; f; f = f->prev)
	f->index = 0;
    else if (d->kind==declPRED)
      d->u.pred.index = 0;
}
