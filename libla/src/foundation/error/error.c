#include <la/error.h>
#include <errno.h>

int la_to_errno(LaError error)
{
  switch (error) {
    case LA_SUCCESS: return 0;
    case LA_DOMAIN_ERROR: return EDOM;
    case LA_OUT_OF_RANGE: return ERANGE;
#ifdef EINVAL
    case LA_INVALID_ARGUMENT: return EINVAL;
#endif
#ifdef ENOMEM
    case LA_OUT_OF_MEMORY: return ENOMEM;
#endif
#ifdef ENODATA
    case LA_NO_DATA: return ENODATA;
#endif
#ifdef ECANCELED 
    case LA_CANCELED: return ECANCELED;
#endif
#ifdef ENOSYS
    case LA_NOT_IMPLEMENTED: return ENOSYS;
#endif
    default: return -1;
  }
}

void la_set_errno(LaError error)
{
  const int code = la_to_errno(error);
  if (code > 0)
  {
    errno = code;
  }
}

const char *la_strerror(LaError error)
{
  switch (error)
  {
    case LA_SUCCESS: return "Success";
    case LA_INVALID_ARGUMENT: return "Invalid argument";
    case LA_OUT_OF_MEMORY: return "Memory allocation failed";
    case LA_NO_DATA: return "No data available";
    case LA_OUT_OF_RANGE: return "Value out of range";
    case LA_DOMAIN_ERROR: return "Domain error";
    case LA_CANCELED: return "Operation canceled";
    case LA_NOT_IMPLEMENTED: return "Not implemented";
    default: return "Unknown libla error";
  }
}
