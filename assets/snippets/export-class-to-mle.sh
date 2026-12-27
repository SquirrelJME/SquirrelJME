#!/bin/sh -e
# ---------------------------------------------------------------------------
# SquirrelJME
#     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
# ---------------------------------------------------------------------------
# SquirrelJME is under the Mozilla Public License Version 2.0.
# See license.mkd for licensing and copyright information.
# ---------------------------------------------------------------------------
# DESCRIPTION: Exports a class file to MLE defines.

# Force C locale
export LC_ALL=C

# Directory of this script
__exeDir="$(dirname -- "$0")"

__nextArg() {
	__naVl="$1"
	
	# Grab the first character to determine if this is an array, class, or not
	__firstChar="$(echo "$__naVl" | cut -c 1)"
	
	# Array?
	if [ "$__firstChar" = "[" ]
	then
		# Remove the array character to get the component type
		__subs="$(echo "$__naVl" | cut -c 2-)"
		
		# Nest in
		printf '[%s' "$(__nextArg "$__subs")" 
		
	# Class?
	elif [ "$__firstChar" = "L" ]
	then
		# Cut to the next semicolon
		__maNm="$(echo "$__naVl" | cut -d ';' -f 1)"
		
		# Then output a class name, note the L is already included
		printf '%s;' "$__maNm"
		
	# A primitive otherwise
	else
		printf '%s' "$__firstChar"
	fi
}

__argToMd() {
	__mdTy="$1"
	
	# Grab the first character to determine if this is an array, class, or not
	__firstChar="$(echo "$__mdTy" | cut -c 1)"
	
	# Array?
	if [ "$__firstChar" = "[" ]
	then
		# Remove the array character to get the component type
		__subs="$(echo "$__mdTy" | cut -c 2-)"
		
		# Print nested array value
		printf 'SJME_MD_A(%s)' "$(__argToMd "$__subs")"
		
	# Class?
	elif [ "$__firstChar" = "L" ]
	then
		# Determine the class name
		__mdNm="$(echo "$__mdTy" | cut -c 2- | cut -d ';' -f 1)"
		
		# Is this a generic bracket?
		if echo "$__mdNm" | \
			grep 'cc\/squirreljme\/jvm\/mle\/brackets\/' | \
			grep 'Bracket$' > /dev/null
		then
			__brck="$(echo "$__mdNm" | \
				sed 's/^.*\/\([A-Za-z]\{1,\}\)Bracket$/\1/')"
			
			printf 'SJME_MD_BRACKET(%s)' "$__brck"
			return
		fi
		
		# This can be aliased
		case "$__mdNm" in
			"java/lang/String")
				printf 'SJME_MD_STRING'
				;;

			"java/lang/Object")
				printf 'SJME_MD_OBJECT'
				;;

			"java/lang/ref/Reference")
				printf 'SJME_MD_REFERENCE'
				;;
				
			"java/lang/ref/ReferenceQueue")
				printf 'SJME_MD_REFERENCE_QUEUE'
				;;

			"java/lang/Class")
				printf 'SJME_MD_CLASS'
				;;

			"java/lang/Thread")
				printf 'SJME_MD_THREAD'
				;;
		
			*)
				# Encapsulate it in a string, since we do not know an alias 
				# for it
				printf 'SJME_MD_L("%s")' "$__mdNm"
				;;
		esac
		
		
	# A primitive otherwise
	else
		printf 'SJME_MD_%s' "$__firstChar"
	fi
}

__argToMp() {
	__mpTy="$1"
	
	# Depends on the type
	case "$__mpTy" in
		Z)
			printf 'SJME_MP_I'
			;;
		B)
			printf 'SJME_MP_I'
			;;
		S)
			printf 'SJME_MP_I'
			;;
		C)
			printf 'SJME_MP_I'
			;;
		I)
			printf 'SJME_MP_I'
			;;
		J)
			printf 'SJME_MP_J'
			;;
		F)
			printf 'SJME_MP_F'
			;;
		D)
			printf 'SJME_MP_D'
			;;
		V)
			printf 'SJME_MP_V'
			;;
	
		# Assume objects otherwise
		*)
			printf 'SJME_MP_L'
			;;
	esac
}

__argsToSub() {
	__atsC="$1"
	__arg="$2"
	
	# Just forward the sub-call
	printf '%s' "$("$__atsC" "$__arg")"
}

__argsTo() {
	__atsT="$1"
	__arTn="$2"
	
	# Start argument line
	printf '\t\t'
	
	# If there are no arguments, then stop
	if [ "$__arTn" = "" ]
	then
		printf "SJME_MDMP___NO_ARGS__"
		return
	fi
	
	# Go through all arguments until nothing is left
	__atNy=""
	while [ -n "$__arTn" ]
	do
		# Move to next line for cleaner output, unless this is the first arg
		if [ -n "$__atNy" ]
		then
			printf '\n\t\t'
		fi
		
		# Get the next argument
		__atNy="$(__nextArg "$__arTn")"
		
		# Chop down
		__chop="$(expr "$(echo -n "$__atNy" | wc -c)" + 1)"
		__arTn="$(echo "$__arTn" | cut -c "$__chop-")"
		
		# Sub-call
		__argsToSub "$__atsT" "$__atNy"
	done
}

# Needs a single class file
if [ "$#" -ne "1" ]
then
	echo "Usage: $0 SqueakShelf.class" 1>&2
	exit 1
fi

# Which class file?
__classFile="$(readlink -f -- "$1")"

# We want natives from it, so go through that
# Note that we only care about native and descriptor lines
__head=""
__name=""
__desc=""
__args=""
__rval=""
javap -verbose "$__classFile" | \
	sed 's/^[ \t]\{1,\}//g' | sed 's/[ \t]\{1,\}$//g' | \
	grep -e " native " -e "descriptor:" | \
	while read __line
do
	# Is this the descriptor line?
	if echo "$__line" | grep '^descriptor:' > /dev/null
	then
		# If there is no name, ignore
		if [ -z "$__name" ] || [ "$__name" = "" ]
		then
			continue
		fi
		
		# We need this
		__desc="$(echo "$__line" | sed 's/^descriptor: *//')"
		
		# Split arguments and return value
		__rval="$(echo "$__desc" | cut -d ')' -f 2)"
		__args="$(echo "$__desc" | cut -d ')' -f 1 | cut -d '(' -f 2)"
		
		# Arguments does get trashed in the sub-scripts
		__mpar="$__args"
		
		# Print pair
		if false
		then
			echo "$__name -> $__rval -> $__args"
		fi
		
		# Open up definition
		printf 'SJME_NVM_MLE_DEFINE(%s,\n' "$__name"
		
		# Handle MD
		printf '\tSJME_MD(%s,\n' "$(__argToMd "$__rval")"
		__argsTo __argToMd "$__args"
		
		# End MD
		printf '),\n'
		
		# Handle MP
		printf '\tSJME_MP(%s,\n' "$(__argToMp "$__rval")"
		__argsTo __argToMp "$__mpar"
		
		# End MP
		printf ')),\n'
		
	# This is just the header line
	else
		# Start with the base head line, ignore any throws
		__head="$(echo "$__line" | sed 's/ throws .*$//')"
		
		# Then ignore any parenthesis, as these are the method parameters
		__head="$(echo "$__head" | sed 's/(.*$//')"
		
		# The name is now the last string on this line, remove everything
		# before it
		__name="$__head"
		while echo "$__name" | grep ' ' > /dev/null
		do
			__head="$(echo "$__head" | cut -d ' ' -f 2-)"
			__name="$__head"
		done
	fi
done

exit 7
