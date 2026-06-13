/* Code to create DIEs from ASTs. */
#ifndef DWARFIDL_CREATE_HPP_
#define DWARFIDL_CREATE_HPP_

#include "dwarfidl/lang.hpp"
#include <dwarfpp/lib.hpp>
#include <vector>
#include <map>

namespace dwarfidl
{
	using namespace dwarf;
	using namespace dwarf::core;

	/* Optional cache mapping an AST node to the DIE created for it. When a DIE
	 * references an as-yet-unresolved identifier we postpone it and retry on a
	 * later pass; without this cache each retry calls make_new again, leaking a
	 * duplicate (partially-built) DIE into the tree and redoing all the work.
	 * Threading a cache lets retries reuse the DIE already created for the node
	 * (same offset/context) and re-attempt only the attribute that failed. The
	 * pointer defaults to null, in which case behaviour is exactly as before. */
	typedef std::map<antlr::tree::Tree *, iterator_base> created_die_cache;

	iterator_base create_dies(antlr::tree::Tree *ast);
	iterator_base create_dies(const iterator_base& parent, antlr::tree::Tree *ast);
	iterator_base create_dies(const iterator_base& parent, const string& some_dwarfidl);
	iterator_base create_one_die(const iterator_base& parent, antlr::tree::Tree *ast,
								 std::vector<std::pair<const iterator_base&, antlr::tree::Tree*> > &postpone,
								 const std::map<antlr::tree::Tree *, iterator_base>& nested
								 = std::map<antlr::tree::Tree *, iterator_base>(),
								 created_die_cache *created = nullptr);
	 iterator_base create_one_die_with_children(const iterator_base& parent, antlr::tree::Tree *ast,
												std::vector<std::pair<const iterator_base&, antlr::tree::Tree*> > &postpone,
												created_die_cache *created = nullptr);
	 iterator_base find_or_create_die(const iterator_base& parent, antlr::tree::Tree *ast,
									  std::vector<std::pair<const iterator_base&, antlr::tree::Tree*> > &postpone,
									  created_die_cache *created = nullptr);

	encap::attribute_value make_attribute_value(antlr::tree::Tree *d, 
		const iterator_base& context, 
		Dwarf_Half attr,
		const std::map<antlr::tree::Tree *, iterator_base>& nested);
}



#endif
