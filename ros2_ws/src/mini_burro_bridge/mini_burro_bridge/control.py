"""Motor commands expire even if a ROS publisher exits without sending zero."""
STOP = (0, 0)


class Control:
    def __init__(self, limit):
        self.limit = limit
        self.encoder_time = self.command_time = float('-inf')
        self.target = STOP
        self.next_send = 0.0
        self.active = False

    def request(self, left, right, now):
        if now - self.encoder_time >= 0.15 or max(abs(left), abs(right)) > self.limit:
            self.target = STOP
            return False
        self.target = (left, right)
        self.command_time = now
        return True

    def tick(self, now):
        if now - self.encoder_time >= 0.15 or now - self.command_time >= 0.15:
            self.target = STOP
        if self.target == STOP:
            if self.active:
                self.active = False
                self.next_send = now
                return STOP
        elif now >= self.next_send:
            self.next_send = now + 0.05
            self.active = True
            return self.target
        return None
