# generated from rosidl_generator_py/resource/_idl.py.em
# with input from mini_burro_msgs:msg/Proximity.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_Proximity(type):
    """Metaclass of message 'Proximity'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('mini_burro_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'mini_burro_msgs.msg.Proximity')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__proximity
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__proximity
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__proximity
            cls._TYPE_SUPPORT = module.type_support_msg__msg__proximity
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__proximity

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class Proximity(metaclass=Metaclass_Proximity):
    """Message class 'Proximity'."""

    __slots__ = [
        '_header',
        '_zumo_us',
        '_left',
        '_front_left',
        '_front_right',
        '_right',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'zumo_us': 'uint32',
        'left': 'uint8',
        'front_left': 'uint8',
        'front_right': 'uint8',
        'right': 'uint8',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.zumo_us = kwargs.get('zumo_us', int())
        self.left = kwargs.get('left', int())
        self.front_left = kwargs.get('front_left', int())
        self.front_right = kwargs.get('front_right', int())
        self.right = kwargs.get('right', int())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.header != other.header:
            return False
        if self.zumo_us != other.zumo_us:
            return False
        if self.left != other.left:
            return False
        if self.front_left != other.front_left:
            return False
        if self.front_right != other.front_right:
            return False
        if self.right != other.right:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def zumo_us(self):
        """Message field 'zumo_us'."""
        return self._zumo_us

    @zumo_us.setter
    def zumo_us(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'zumo_us' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'zumo_us' field must be an unsigned integer in [0, 4294967295]"
        self._zumo_us = value

    @builtins.property
    def left(self):
        """Message field 'left'."""
        return self._left

    @left.setter
    def left(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'left' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'left' field must be an unsigned integer in [0, 255]"
        self._left = value

    @builtins.property
    def front_left(self):
        """Message field 'front_left'."""
        return self._front_left

    @front_left.setter
    def front_left(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'front_left' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'front_left' field must be an unsigned integer in [0, 255]"
        self._front_left = value

    @builtins.property
    def front_right(self):
        """Message field 'front_right'."""
        return self._front_right

    @front_right.setter
    def front_right(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'front_right' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'front_right' field must be an unsigned integer in [0, 255]"
        self._front_right = value

    @builtins.property
    def right(self):
        """Message field 'right'."""
        return self._right

    @right.setter
    def right(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'right' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'right' field must be an unsigned integer in [0, 255]"
        self._right = value
