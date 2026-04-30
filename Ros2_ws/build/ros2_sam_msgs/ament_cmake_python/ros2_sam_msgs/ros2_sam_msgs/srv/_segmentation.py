# generated from rosidl_generator_py/resource/_idl.py.em
# with input from ros2_sam_msgs:srv/Segmentation.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'query_labels'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_Segmentation_Request(type):
    """Metaclass of message 'Segmentation_Request'."""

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
            module = import_type_support('ros2_sam_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'ros2_sam_msgs.srv.Segmentation_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__segmentation__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__segmentation__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__segmentation__request
            cls._TYPE_SUPPORT = module.type_support_msg__srv__segmentation__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__segmentation__request

            from geometry_msgs.msg import Point
            if Point.__class__._TYPE_SUPPORT is None:
                Point.__class__.__import_type_support__()

            from sensor_msgs.msg import Image
            if Image.__class__._TYPE_SUPPORT is None:
                Image.__class__.__import_type_support__()

            from std_msgs.msg import Int32MultiArray
            if Int32MultiArray.__class__._TYPE_SUPPORT is None:
                Int32MultiArray.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class Segmentation_Request(metaclass=Metaclass_Segmentation_Request):
    """Message class 'Segmentation_Request'."""

    __slots__ = [
        '_image',
        '_query_points',
        '_query_labels',
        '_boxes',
        '_multimask',
        '_logits',
    ]

    _fields_and_field_types = {
        'image': 'sensor_msgs/Image',
        'query_points': 'sequence<geometry_msgs/Point>',
        'query_labels': 'sequence<int32>',
        'boxes': 'std_msgs/Int32MultiArray',
        'multimask': 'boolean',
        'logits': 'boolean',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['sensor_msgs', 'msg'], 'Image'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['geometry_msgs', 'msg'], 'Point')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('int32')),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Int32MultiArray'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from sensor_msgs.msg import Image
        self.image = kwargs.get('image', Image())
        self.query_points = kwargs.get('query_points', [])
        self.query_labels = array.array('i', kwargs.get('query_labels', []))
        from std_msgs.msg import Int32MultiArray
        self.boxes = kwargs.get('boxes', Int32MultiArray())
        self.multimask = kwargs.get('multimask', bool())
        self.logits = kwargs.get('logits', bool())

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
        if self.image != other.image:
            return False
        if self.query_points != other.query_points:
            return False
        if self.query_labels != other.query_labels:
            return False
        if self.boxes != other.boxes:
            return False
        if self.multimask != other.multimask:
            return False
        if self.logits != other.logits:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def image(self):
        """Message field 'image'."""
        return self._image

    @image.setter
    def image(self, value):
        if __debug__:
            from sensor_msgs.msg import Image
            assert \
                isinstance(value, Image), \
                "The 'image' field must be a sub message of type 'Image'"
        self._image = value

    @builtins.property
    def query_points(self):
        """Message field 'query_points'."""
        return self._query_points

    @query_points.setter
    def query_points(self, value):
        if __debug__:
            from geometry_msgs.msg import Point
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, Point) for v in value) and
                 True), \
                "The 'query_points' field must be a set or sequence and each value of type 'Point'"
        self._query_points = value

    @builtins.property
    def query_labels(self):
        """Message field 'query_labels'."""
        return self._query_labels

    @query_labels.setter
    def query_labels(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'i', \
                "The 'query_labels' array.array() must have the type code of 'i'"
            self._query_labels = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, int) for v in value) and
                 all(val >= -2147483648 and val < 2147483648 for val in value)), \
                "The 'query_labels' field must be a set or sequence and each value of type 'int' and each integer in [-2147483648, 2147483647]"
        self._query_labels = array.array('i', value)

    @builtins.property
    def boxes(self):
        """Message field 'boxes'."""
        return self._boxes

    @boxes.setter
    def boxes(self, value):
        if __debug__:
            from std_msgs.msg import Int32MultiArray
            assert \
                isinstance(value, Int32MultiArray), \
                "The 'boxes' field must be a sub message of type 'Int32MultiArray'"
        self._boxes = value

    @builtins.property
    def multimask(self):
        """Message field 'multimask'."""
        return self._multimask

    @multimask.setter
    def multimask(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'multimask' field must be of type 'bool'"
        self._multimask = value

    @builtins.property
    def logits(self):
        """Message field 'logits'."""
        return self._logits

    @logits.setter
    def logits(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'logits' field must be of type 'bool'"
        self._logits = value


# Import statements for member types

# Member 'scores'
# already imported above
# import array

# already imported above
# import builtins

import math  # noqa: E402, I100

# already imported above
# import rosidl_parser.definition


class Metaclass_Segmentation_Response(type):
    """Metaclass of message 'Segmentation_Response'."""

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
            module = import_type_support('ros2_sam_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'ros2_sam_msgs.srv.Segmentation_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__segmentation__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__segmentation__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__segmentation__response
            cls._TYPE_SUPPORT = module.type_support_msg__srv__segmentation__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__segmentation__response

            from sensor_msgs.msg import Image
            if Image.__class__._TYPE_SUPPORT is None:
                Image.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class Segmentation_Response(metaclass=Metaclass_Segmentation_Response):
    """Message class 'Segmentation_Response'."""

    __slots__ = [
        '_masks',
        '_scores',
        '_logits',
    ]

    _fields_and_field_types = {
        'masks': 'sequence<sensor_msgs/Image>',
        'scores': 'sequence<float>',
        'logits': 'sequence<sensor_msgs/Image>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['sensor_msgs', 'msg'], 'Image')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('float')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['sensor_msgs', 'msg'], 'Image')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.masks = kwargs.get('masks', [])
        self.scores = array.array('f', kwargs.get('scores', []))
        self.logits = kwargs.get('logits', [])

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
        if self.masks != other.masks:
            return False
        if self.scores != other.scores:
            return False
        if self.logits != other.logits:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def masks(self):
        """Message field 'masks'."""
        return self._masks

    @masks.setter
    def masks(self, value):
        if __debug__:
            from sensor_msgs.msg import Image
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, Image) for v in value) and
                 True), \
                "The 'masks' field must be a set or sequence and each value of type 'Image'"
        self._masks = value

    @builtins.property
    def scores(self):
        """Message field 'scores'."""
        return self._scores

    @scores.setter
    def scores(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'f', \
                "The 'scores' array.array() must have the type code of 'f'"
            self._scores = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -3.402823466e+38 or val > 3.402823466e+38) or math.isinf(val) for val in value)), \
                "The 'scores' field must be a set or sequence and each value of type 'float' and each float in [-340282346600000016151267322115014000640.000000, 340282346600000016151267322115014000640.000000]"
        self._scores = array.array('f', value)

    @builtins.property
    def logits(self):
        """Message field 'logits'."""
        return self._logits

    @logits.setter
    def logits(self, value):
        if __debug__:
            from sensor_msgs.msg import Image
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, Image) for v in value) and
                 True), \
                "The 'logits' field must be a set or sequence and each value of type 'Image'"
        self._logits = value


class Metaclass_Segmentation(type):
    """Metaclass of service 'Segmentation'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('ros2_sam_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'ros2_sam_msgs.srv.Segmentation')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__srv__segmentation

            from ros2_sam_msgs.srv import _segmentation
            if _segmentation.Metaclass_Segmentation_Request._TYPE_SUPPORT is None:
                _segmentation.Metaclass_Segmentation_Request.__import_type_support__()
            if _segmentation.Metaclass_Segmentation_Response._TYPE_SUPPORT is None:
                _segmentation.Metaclass_Segmentation_Response.__import_type_support__()


class Segmentation(metaclass=Metaclass_Segmentation):
    from ros2_sam_msgs.srv._segmentation import Segmentation_Request as Request
    from ros2_sam_msgs.srv._segmentation import Segmentation_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')
